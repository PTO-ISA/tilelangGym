#!/usr/bin/env python3
"""ST-SV8 — Case-3 end-to-end: reduce + reduced eltwise + bcast mul.

Input ``X[R,C]`` fp16; output ``Out[R,C]`` fp16 =
``x * sf_inv[i, j//G]`` where
``sf_inv[i,g] = 1 / max(absmax(X[i, g*G:(g+1)*G]), 1e-6)``.

Defaults: R=64, C=128, G=16, T=32.

Arms (separate ``@T.prim_func`` bodies):

Kept ladder (SIMT climb):
- ``live`` — Base. Fragment ``sf_inv``; consumer ``Parallel(R,CG)+serial(G)``.
- ``serial`` — one group per thread in registers.
- ``coalesced`` — ``tid + k*threads`` ownership; leader abs walk.
- ``vec_reduce`` — one group per thread; float4 abs reload.
- ``pack_x`` — packed ``float16x2`` X load on vec_reduce.
- ``warp_reduce`` — G=16/32: lanes 0..G-1 own one group element,
  idle lanes contribute 0; ``T.warp_reduce_max``; multi-group per warp.
- ``warp_reduce3`` — **working body**: warp_reduce with the per-warp group
  walk software-pipelined (next group's UB load issued before the current
  group's REDUX/FDIV/FMUL/STS). ``SV8_WR3_PIECES`` env optionally splits
  the walk into equal VF pieces.

Also in source: ``spill_dist`` (baseline variant, not the climb).

Discarded climb arms (kept for the exploration note): ``tree``,
``icache``, ``pack_x2``, ``pack_inv``, ``pack_own``, ``pack_abs``,
``warp_reduce2`` (2-piece row split of the non-pipelined body: refill
gone but the second VF launch tax wins, 2840 > 2810).
"""
from __future__ import annotations

import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

from harness import boot, compile_prim, set_out  # noqa: E402


def build_sv8(R: int, C: int, G: int, threads: int, arm: str):
    import tilelang.ascend.language as T

    CG = C // G

    if arm == "serial":

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                x_ub = T.alloc_shared((R, C), "float16")
                out_ub = T.alloc_shared((R, C), "float16")
                T.copy(X, x_ub)
                with T.SimtVF(threads=threads):
                    for i, g in T.Parallel(R, CG):
                        vals = [T.alloc_var("float32") for _ in range(G)]
                        for t in list(range(G)):
                            vals[t] = T.Cast("float32", x_ub[i, g * G + t])
                        m = T.alloc_var("float32", init=0.0)
                        for t in list(range(G)):
                            vv = vals[t]
                            m = T.max(m, T.max(vv, -vv))
                        inv = T.float32(1.0) / T.max(m, T.float32(1e-6))
                        for t in list(range(G)):
                            out_ub[i, g * G + t] = T.Cast("float16", vals[t] * inv)
                T.copy(out_ub, Out)

        return main

    if arm == "coalesced":
        wpt = (R * C) // threads
        n_el = R * C
        n_groups = n_el // G

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                x_ub = T.alloc_shared((R, C), "float16")
                out_ub = T.alloc_shared((R, C), "float16")
                # Abs of each element, written once. The original value stays in vals.
                abs_ub = T.alloc_shared((n_el,), "float32")
                scale_ub = T.alloc_shared((n_groups,), "float32")
                T.copy(X, x_ub)
                with T.SimtVF(threads=threads):
                    tid = T.get_thread_binding()
                    vals = [T.alloc_var("float32") for _ in range(wpt)]
                    invs = [T.alloc_var("float32") for _ in range(wpt)]
                    # Coalesced load: lane t reads element tid+t, then tid+threads, ...
                    for k in list(range(wpt)):
                        p = tid + k * threads
                        vals[k] = T.Cast("float32", x_ub[p // C, p % C])
                        abs_ub[p] = T.max(vals[k], -vals[k])
                    T.sync_threads()
                    # One thread per group reads the G abs values, once, contiguously.
                    if tid % G == 0:
                        for k in list(range(wpt)):
                            p = tid + k * threads
                            m = T.alloc_var("float32", init=0.0)
                            for t in list(range(G)):
                                m = T.max(m, abs_ub[p + t])
                            scale_ub[p // G] = m
                    T.sync_threads()
                    for k in list(range(wpt)):
                        p = tid + k * threads
                        invs[k] = T.float32(1.0) / T.max(scale_ub[p // G], T.float32(1e-6))
                    for k in list(range(wpt)):
                        p = tid + k * threads
                        out_ub[p // C, p % C] = T.Cast("float16", vals[k] * invs[k])
                T.copy(out_ub, Out)

        return main

    if arm == "icache":
        wpt = (R * C) // threads
        pieces = int(__import__("os").environ.get("SV8_ICACHE_PIECES", "8"))
        piece = wpt // pieces
        n_el = R * C
        n_groups = n_el // G

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                x_ub = T.alloc_shared((R, C), "float16")
                out_ub = T.alloc_shared((R, C), "float16")
                abs_ub = T.alloc_shared((n_el,), "float32")
                scale_ub = T.alloc_shared((n_groups,), "float32")
                T.copy(X, x_ub)
                # Equal pieces of the k loop. Each piece is its own VF.
                for piece_i in range(pieces):
                    k0 = piece_i * piece
                    with T.SimtVF(threads=threads):
                        tid = T.get_thread_binding()
                        vals = [T.alloc_var("float32") for _ in range(piece)]
                        invs = [T.alloc_var("float32") for _ in range(piece)]
                        for k in list(range(piece)):
                            p = tid + (k0 + k) * threads
                            vals[k] = T.Cast("float32", x_ub[p // C, p % C])
                            abs_ub[p] = T.max(vals[k], -vals[k])
                        T.sync_threads()
                        if tid % G == 0:
                            for k in list(range(piece)):
                                p = tid + (k0 + k) * threads
                                m = T.alloc_var("float32", init=0.0)
                                for t in list(range(G)):
                                    m = T.max(m, abs_ub[p + t])
                                scale_ub[p // G] = m
                        T.sync_threads()
                        for k in list(range(piece)):
                            p = tid + (k0 + k) * threads
                            invs[k] = T.float32(1.0) / T.max(scale_ub[p // G], T.float32(1e-6))
                        for k in list(range(piece)):
                            p = tid + (k0 + k) * threads
                            out_ub[p // C, p % C] = T.Cast("float16", vals[k] * invs[k])
                T.copy(out_ub, Out)

        return main

    if arm == "vec_reduce":
        # Coalesced fill of abs_ub, then SV5-style reduce: every thread owns
        # one group (n_groups == threads here) and loads it as float32x4.
        # A predicated leader Ramp scalarizes; a full-warp Ramp becomes
        # *(__ubuf__ float4*) as in SV5.
        if G % 4 != 0:
            raise ValueError(f"vec_reduce needs G multiple of 4, got {G}")
        wpt = (R * C) // threads
        n_el = R * C
        n_groups = n_el // G
        if n_groups != threads:
            raise ValueError(
                f"vec_reduce wants one group per thread; n_groups={n_groups} threads={threads}"
            )

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                x_ub = T.alloc_shared((R, C), "float16")
                out_ub = T.alloc_shared((R, C), "float16")
                abs_ub = T.alloc_shared((n_el,), "float32")
                scale_ub = T.alloc_shared((n_groups,), "float32")
                T.copy(X, x_ub)
                with T.SimtVF(threads=threads):
                    tid = T.get_thread_binding()
                    vals = [T.alloc_var("float32") for _ in range(wpt)]
                    invs = [T.alloc_var("float32") for _ in range(wpt)]
                    for k in list(range(wpt)):
                        p = tid + k * threads
                        vals[k] = T.Cast("float32", x_ub[p // C, p % C])
                        abs_ub[p] = T.max(vals[k], -vals[k])
                    T.sync_threads()
                    # One group per thread. Contiguous G floats → 4× float4.
                    v4s = T.alloc_local((G // 4,), "float32x4")
                    base = tid * G
                    for t4 in T.unroll(G // 4):
                        v4s[t4] = abs_ub[T.Ramp(base + t4 * 4, 1, 4)]
                    m = T.alloc_var("float32", init=0.0)
                    for t4 in T.serial(G // 4):
                        m = T.max(m, T.extract_lane(v4s[t4], 0))
                        m = T.max(m, T.extract_lane(v4s[t4], 1))
                        m = T.max(m, T.extract_lane(v4s[t4], 2))
                        m = T.max(m, T.extract_lane(v4s[t4], 3))
                    scale_ub[tid] = m
                    T.sync_threads()
                    for k in list(range(wpt)):
                        p = tid + k * threads
                        invs[k] = T.float32(1.0) / T.max(scale_ub[p // G], T.float32(1e-6))
                    for k in list(range(wpt)):
                        p = tid + k * threads
                        out_ub[p // C, p % C] = T.Cast("float16", vals[k] * invs[k])
                T.copy(out_ub, Out)

        return main

    if arm == "pack_x":
        # vec_reduce + packed X load: each thread loads float16x2 at word
        # index tid + i*threads (4 B between lanes, 128 B/warp issue).
        if G % 4 != 0:
            raise ValueError(f"pack_x needs G multiple of 4, got {G}")
        n_el = R * C
        n_words = n_el // 2
        wpt_words = n_words // threads
        n_groups = n_el // G
        if n_groups != threads:
            raise ValueError(
                f"pack_x wants one group per thread; n_groups={n_groups} threads={threads}"
            )
        if n_el % 2 != 0 or n_words % threads != 0:
            raise ValueError(f"pack_x needs even numel divisible by 2*threads; n_el={n_el}")

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                # R*C (not n_el) so PEP563 annotation eval still finds R,C in nonlocals.
                x_ub = T.alloc_shared((R * C,), "float16")
                out_ub = T.alloc_shared((R * C,), "float16")
                abs_ub = T.alloc_shared((R * C,), "float32")
                scale_ub = T.alloc_shared((n_groups,), "float32")
                T.copy(X, x_ub)
                with T.SimtVF(threads=threads):
                    tid = T.get_thread_binding()
                    vals = [T.alloc_var("float32") for _ in range(wpt_words * 2)]
                    for i in list(range(wpt_words)):
                        w = tid + i * threads
                        pair = T.Cast(
                            "float32x2",
                            T.reinterpret(x_ub[T.Ramp(2 * w, 1, 2)], "float16x2"),
                        )
                        v0 = T.extract_lane(pair, 0)
                        v1 = T.extract_lane(pair, 1)
                        vals[2 * i] = v0
                        vals[2 * i + 1] = v1
                        abs_ub[2 * w] = T.max(v0, -v0)
                        abs_ub[2 * w + 1] = T.max(v1, -v1)
                    T.sync_threads()
                    v4s = T.alloc_local((G // 4,), "float32x4")
                    base = tid * G
                    for t4 in T.unroll(G // 4):
                        v4s[t4] = abs_ub[T.Ramp(base + t4 * 4, 1, 4)]
                    m = T.alloc_var("float32", init=0.0)
                    for t4 in T.serial(G // 4):
                        m = T.max(m, T.extract_lane(v4s[t4], 0))
                        m = T.max(m, T.extract_lane(v4s[t4], 1))
                        m = T.max(m, T.extract_lane(v4s[t4], 2))
                        m = T.max(m, T.extract_lane(v4s[t4], 3))
                    scale_ub[tid] = m
                    T.sync_threads()
                    for i in list(range(wpt_words)):
                        w = tid + i * threads
                        p0 = 2 * w
                        p1 = p0 + 1
                        inv0 = T.float32(1.0) / T.max(scale_ub[p0 // G], T.float32(1e-6))
                        inv1 = T.float32(1.0) / T.max(scale_ub[p1 // G], T.float32(1e-6))
                        out_ub[p0] = T.Cast("float16", vals[2 * i] * inv0)
                        out_ub[p1] = T.Cast("float16", vals[2 * i + 1] * inv1)
                T.copy(out_ub, Out)

        return main

    if arm == "warp_reduce":
        # G=16 half-warp ownership. Warp 32; lanes 0..15 load one element of
        # the current group (coalesced); lanes 16..31 feed 0 into the reduce.
        # T.warp_reduce_max → asc_reduce_max; no abs_ub / scale_ub / barriers.
        # n_groups groups round-robin across n_warps (multi-group per warp).
        WARP = 32
        if G not in (16, 32):
            raise ValueError(f"warp_reduce arm supports G=16/32, got {G}")
        if threads % WARP != 0:
            raise ValueError(f"warp_reduce needs threads multiple of {WARP}, got {threads}")
        n_el = R * C
        n_groups = n_el // G
        n_warps = threads // WARP
        if n_groups % n_warps != 0:
            raise ValueError(
                f"warp_reduce needs n_groups divisible by n_warps; "
                f"n_groups={n_groups} n_warps={n_warps}"
            )
        groups_per_warp = n_groups // n_warps

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                x_ub = T.alloc_shared((R, C), "float16")
                out_ub = T.alloc_shared((R, C), "float16")
                T.copy(X, x_ub)
                with T.SimtVF(threads=threads):
                    tid = T.get_thread_binding()
                    warp_id = tid // WARP
                    lane = tid % WARP
                    v = T.alloc_var("float32", init=0.0)
                    a = T.alloc_var("float32", init=0.0)
                    for k in list(range(groups_per_warp)):
                        g = warp_id + k * n_warps
                        a = T.float32(0.0)
                        v = T.float32(0.0)
                        if lane < G:
                            p = g * G + lane
                            v = T.Cast("float32", x_ub[p // C, p % C])
                            a = T.max(v, -v)
                        m = T.warp_reduce_max(a)
                        if lane < G:
                            inv = T.float32(1.0) / T.max(m, T.float32(1e-6))
                            p = g * G + lane
                            out_ub[p // C, p % C] = T.Cast("float16", v * inv)
                T.copy(out_ub, Out)

        return main

    if arm == "warp_reduce2":
        # Warp reduce with the per-warp group walk cut into 2 equal pieces.
        # Same math and ownership as warp_reduce; each piece is its own VF
        # launch of groups_per_warp/2 groups (i-cache equal-piece split).
        WARP = 32
        PIECES = 2
        if G not in (16, 32):
            raise ValueError(f"warp_reduce2 arm supports G=16/32, got {G}")
        if threads % WARP != 0:
            raise ValueError(f"warp_reduce2 needs threads multiple of {WARP}, got {threads}")
        n_el = R * C
        n_groups = n_el // G
        n_warps = threads // WARP
        if n_groups % n_warps != 0:
            raise ValueError(
                f"warp_reduce2 needs n_groups divisible by n_warps; "
                f"n_groups={n_groups} n_warps={n_warps}"
            )
        groups_per_warp = n_groups // n_warps
        if groups_per_warp % PIECES != 0:
            raise ValueError(
                f"warp_reduce2 needs groups_per_warp divisible by {PIECES}; got {groups_per_warp}"
            )
        piece = groups_per_warp // PIECES

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                x_ub = T.alloc_shared((R, C), "float16")
                out_ub = T.alloc_shared((R, C), "float16")
                T.copy(X, x_ub)
                for piece_i in range(PIECES):
                    with T.SimtVF(threads=threads):
                        tid = T.get_thread_binding()
                        warp_id = tid // WARP
                        lane = tid % WARP
                        v = T.alloc_var("float32", init=0.0)
                        a = T.alloc_var("float32", init=0.0)
                        for k in list(range(piece)):
                            g = warp_id + (piece_i * piece + k) * n_warps
                            a = T.float32(0.0)
                            v = T.float32(0.0)
                            if lane < G:
                                p = g * G + lane
                                v = T.Cast("float32", x_ub[p // C, p % C])
                                a = T.max(v, -v)
                            m = T.warp_reduce_max(a)
                            if lane < G:
                                inv = T.float32(1.0) / T.max(m, T.float32(1e-6))
                                p = g * G + lane
                                out_ub[p // C, p % C] = T.Cast("float16", v * inv)
                T.copy(out_ub, Out)

        return main

    if arm == "warp_reduce3":
        # warp_reduce with the per-warp group walk software-pipelined: the next
        # group's UB load is issued before the current group's REDUX/FDIV/FMUL/
        # STS, so the ~40-tick UB load latency overlaps compute instead of
        # stalling the warp. SV8_WR3_PIECES optionally cuts the walk into equal
        # VF pieces on top (default 1 = unsplit, directly comparable to the
        # kept warp_reduce schedule).
        import os

        WARP = 32
        PIECES = int(os.environ.get("SV8_WR3_PIECES", "1"))
        if G not in (16, 32):
            raise ValueError(f"warp_reduce3 arm supports G=16/32, got {G}")
        if threads % WARP != 0:
            raise ValueError(f"warp_reduce3 needs threads multiple of {WARP}, got {threads}")
        n_el = R * C
        n_groups = n_el // G
        n_warps = threads // WARP
        if n_groups % n_warps != 0:
            raise ValueError(
                f"warp_reduce3 needs n_groups divisible by n_warps; "
                f"n_groups={n_groups} n_warps={n_warps}"
            )
        groups_per_warp = n_groups // n_warps
        if groups_per_warp % PIECES != 0:
            raise ValueError(
                f"warp_reduce3 needs groups_per_warp divisible by {PIECES}; got {groups_per_warp}"
            )
        gpp = groups_per_warp // PIECES

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                x_ub = T.alloc_shared((R, C), "float16")
                out_ub = T.alloc_shared((R, C), "float16")
                T.copy(X, x_ub)
                for piece_i in range(PIECES):
                    with T.SimtVF(threads=threads):
                        tid = T.get_thread_binding()
                        warp_id = tid // WARP
                        lane = tid % WARP
                        v_cur = T.alloc_var("float32", init=0.0)
                        v_nxt = T.alloc_var("float32", init=0.0)
                        # Preload this piece's first group.
                        if lane < G:
                            g = warp_id + piece_i * gpp * n_warps
                            p = g * G + lane
                            v_cur = T.Cast("float32", x_ub[p // C, p % C])
                        for k in list(range(gpp)):
                            g = warp_id + (piece_i * gpp + k) * n_warps
                            # Issue group k+1's load now; its latency hides
                            # under group k's REDUX/FDIV/FMUL/STS below.
                            if k + 1 < gpp and lane < G:
                                gn = g + n_warps
                                pn = gn * G + lane
                                v_nxt = T.Cast("float32", x_ub[pn // C, pn % C])
                            a = T.max(v_cur, -v_cur)
                            m = T.warp_reduce_max(a)
                            if lane < G:
                                inv = T.float32(1.0) / T.max(m, T.float32(1e-6))
                                p = g * G + lane
                                out_ub[p // C, p % C] = T.Cast("float16", v_cur * inv)
                            v_cur = v_nxt
                T.copy(out_ub, Out)

        return main

    if arm == "warp_g64":
        # Probe only: G=64/128, full warp. G=64: one fp16x2 per lane (64
        # elems/group). G=128: two fp16x2 per lane + in-thread max over the
        # pairs. Not a climb rung; for LDS issued-width rate vs G=16 scalar half.
        WARP = 32
        if G not in (64, 128):
            raise ValueError(f"warp_g64 arm supports G=64/128, got {G}")
        if C < 64:
            raise ValueError(f"warp_g64 needs C >= 64, got {C}")
        if threads % WARP != 0:
            raise ValueError(f"warp_g64 needs threads multiple of {WARP}, got {threads}")
        n_el = R * C
        n_groups = n_el // G
        n_warps = threads // WARP
        if n_groups % n_warps != 0:
            raise ValueError(
                f"warp_g64 needs n_groups divisible by n_warps; "
                f"n_groups={n_groups} n_warps={n_warps}"
            )
        groups_per_warp = n_groups // n_warps

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                x_ub = T.alloc_shared((R * C,), "float16")
                out_ub = T.alloc_shared((R * C,), "float16")
                T.copy(X, x_ub)
                with T.SimtVF(threads=threads):
                    tid = T.get_thread_binding()
                    warp_id = tid // WARP
                    lane = tid % WARP
                    pairs = G // 64  # 1 pair at G=64, 2 pairs at G=128
                    v0 = T.alloc_var("float32", init=0.0)
                    v1 = T.alloc_var("float32", init=0.0)
                    w0 = T.alloc_var("float32", init=0.0)
                    w1 = T.alloc_var("float32", init=0.0)
                    a = T.alloc_var("float32", init=0.0)
                    for k in list(range(groups_per_warp)):
                        g = warp_id + k * n_warps
                        base = g * G + lane * 2
                        pair = T.Cast(
                            "float32x2",
                            T.reinterpret(x_ub[T.Ramp(base, 1, 2)], "float16x2"),
                        )
                        v0 = T.extract_lane(pair, 0)
                        v1 = T.extract_lane(pair, 1)
                        a = T.max(T.max(v0, -v0), T.max(v1, -v1))
                        if pairs > 1:
                            pair2 = T.Cast(
                                "float32x2",
                                T.reinterpret(x_ub[T.Ramp(base + 64, 1, 2)], "float16x2"),
                            )
                            w0 = T.extract_lane(pair2, 0)
                            w1 = T.extract_lane(pair2, 1)
                            a = T.max(a, T.max(T.max(w0, -w0), T.max(w1, -w1)))
                        m = T.warp_reduce_max(a)
                        inv = T.float32(1.0) / T.max(m, T.float32(1e-6))
                        out_ub[base] = T.Cast("float16", v0 * inv)
                        out_ub[base + 1] = T.Cast("float16", v1 * inv)
                        if pairs > 1:
                            out_ub[base + 64] = T.Cast("float16", w0 * inv)
                            out_ub[base + 65] = T.Cast("float16", w1 * inv)
                T.copy(out_ub, Out)

        return main

    if arm == "pack_x2":
        # pack_x + one reciprocal per half2 when both lanes share a group
        # (consecutive elements almost always do). Cuts duplicate FDIV and
        # the matching scale LDS that pack_x issued twice.
        if G % 4 != 0:
            raise ValueError(f"pack_x2 needs G multiple of 4, got {G}")
        n_el = R * C
        n_words = n_el // 2
        wpt_words = n_words // threads
        n_groups = n_el // G
        if n_groups != threads:
            raise ValueError(
                f"pack_x2 wants one group per thread; n_groups={n_groups} threads={threads}"
            )
        if n_el % 2 != 0 or n_words % threads != 0:
            raise ValueError(f"pack_x2 needs even numel divisible by 2*threads; n_el={n_el}")

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                x_ub = T.alloc_shared((R * C,), "float16")
                out_ub = T.alloc_shared((R * C,), "float16")
                abs_ub = T.alloc_shared((R * C,), "float32")
                scale_ub = T.alloc_shared((n_groups,), "float32")
                T.copy(X, x_ub)
                with T.SimtVF(threads=threads):
                    tid = T.get_thread_binding()
                    vals = [T.alloc_var("float32") for _ in range(wpt_words * 2)]
                    for i in list(range(wpt_words)):
                        w = tid + i * threads
                        pair = T.Cast(
                            "float32x2",
                            T.reinterpret(x_ub[T.Ramp(2 * w, 1, 2)], "float16x2"),
                        )
                        v0 = T.extract_lane(pair, 0)
                        v1 = T.extract_lane(pair, 1)
                        vals[2 * i] = v0
                        vals[2 * i + 1] = v1
                        abs_ub[2 * w] = T.max(v0, -v0)
                        abs_ub[2 * w + 1] = T.max(v1, -v1)
                    T.sync_threads()
                    v4s = T.alloc_local((G // 4,), "float32x4")
                    base = tid * G
                    for t4 in T.unroll(G // 4):
                        v4s[t4] = abs_ub[T.Ramp(base + t4 * 4, 1, 4)]
                    m = T.alloc_var("float32", init=0.0)
                    for t4 in T.serial(G // 4):
                        m = T.max(m, T.extract_lane(v4s[t4], 0))
                        m = T.max(m, T.extract_lane(v4s[t4], 1))
                        m = T.max(m, T.extract_lane(v4s[t4], 2))
                        m = T.max(m, T.extract_lane(v4s[t4], 3))
                    scale_ub[tid] = m
                    T.sync_threads()
                    for i in list(range(wpt_words)):
                        w = tid + i * threads
                        p0 = 2 * w
                        p1 = p0 + 1
                        g0 = p0 // G
                        inv = T.float32(1.0) / T.max(scale_ub[g0], T.float32(1e-6))
                        out_ub[p0] = T.Cast("float16", vals[2 * i] * inv)
                        # Same group for consecutive halves except at group edges.
                        if p1 // G == g0:
                            out_ub[p1] = T.Cast("float16", vals[2 * i + 1] * inv)
                        else:
                            inv1 = T.float32(1.0) / T.max(scale_ub[p1 // G], T.float32(1e-6))
                            out_ub[p1] = T.Cast("float16", vals[2 * i + 1] * inv1)
                T.copy(out_ub, Out)

        return main

    if arm == "pack_inv":
        # pack_x + store reciprocal once per group. Consumer only loads the
        # inv (no FDIV on the half2 path). Hits FDIV volume: 128 warp issues
        # → 16. Scale LDS count stays; LDS busy may still shrink if the
        # consumer no longer serializes behind FDIV.
        if G % 4 != 0:
            raise ValueError(f"pack_inv needs G multiple of 4, got {G}")
        n_el = R * C
        n_words = n_el // 2
        wpt_words = n_words // threads
        n_groups = n_el // G
        if n_groups != threads:
            raise ValueError(
                f"pack_inv wants one group per thread; n_groups={n_groups} threads={threads}"
            )
        if n_el % 2 != 0 or n_words % threads != 0:
            raise ValueError(f"pack_inv needs even numel divisible by 2*threads; n_el={n_el}")

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                x_ub = T.alloc_shared((R * C,), "float16")
                out_ub = T.alloc_shared((R * C,), "float16")
                abs_ub = T.alloc_shared((R * C,), "float32")
                scale_ub = T.alloc_shared((n_groups,), "float32")
                T.copy(X, x_ub)
                with T.SimtVF(threads=threads):
                    tid = T.get_thread_binding()
                    vals = [T.alloc_var("float32") for _ in range(wpt_words * 2)]
                    for i in list(range(wpt_words)):
                        w = tid + i * threads
                        pair = T.Cast(
                            "float32x2",
                            T.reinterpret(x_ub[T.Ramp(2 * w, 1, 2)], "float16x2"),
                        )
                        v0 = T.extract_lane(pair, 0)
                        v1 = T.extract_lane(pair, 1)
                        vals[2 * i] = v0
                        vals[2 * i + 1] = v1
                        abs_ub[2 * w] = T.max(v0, -v0)
                        abs_ub[2 * w + 1] = T.max(v1, -v1)
                    T.sync_threads()
                    v4s = T.alloc_local((G // 4,), "float32x4")
                    base = tid * G
                    for t4 in T.unroll(G // 4):
                        v4s[t4] = abs_ub[T.Ramp(base + t4 * 4, 1, 4)]
                    m = T.alloc_var("float32", init=0.0)
                    for t4 in T.serial(G // 4):
                        m = T.max(m, T.extract_lane(v4s[t4], 0))
                        m = T.max(m, T.extract_lane(v4s[t4], 1))
                        m = T.max(m, T.extract_lane(v4s[t4], 2))
                        m = T.max(m, T.extract_lane(v4s[t4], 3))
                    scale_ub[tid] = T.float32(1.0) / T.max(m, T.float32(1e-6))
                    T.sync_threads()
                    for i in list(range(wpt_words)):
                        w = tid + i * threads
                        p0 = 2 * w
                        p1 = p0 + 1
                        g0 = p0 // G
                        inv = scale_ub[g0]
                        out_ub[p0] = T.Cast("float16", vals[2 * i] * inv)
                        if p1 // G == g0:
                            out_ub[p1] = T.Cast("float16", vals[2 * i + 1] * inv)
                        else:
                            out_ub[p1] = T.Cast("float16", vals[2 * i + 1] * scale_ub[p1 // G])
                T.copy(out_ub, Out)

        return main

    if arm == "pack_abs":
        # pack_x + store abs as float32x2 (one STS per half2 instead of two
        # scalar STS). Targets fill-phase STS pollution that stretches the
        # first barrier into the slow group-strided float4 LDS window.
        if G % 4 != 0:
            raise ValueError(f"pack_abs needs G multiple of 4, got {G}")
        n_el = R * C
        n_words = n_el // 2
        wpt_words = n_words // threads
        n_groups = n_el // G
        if n_groups != threads:
            raise ValueError(
                f"pack_abs wants one group per thread; n_groups={n_groups} threads={threads}"
            )
        if n_el % 2 != 0 or n_words % threads != 0:
            raise ValueError(f"pack_abs needs even numel divisible by 2*threads; n_el={n_el}")

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                x_ub = T.alloc_shared((R * C,), "float16")
                out_ub = T.alloc_shared((R * C,), "float16")
                abs_ub = T.alloc_shared((R * C,), "float32")
                scale_ub = T.alloc_shared((n_groups,), "float32")
                T.copy(X, x_ub)
                with T.SimtVF(threads=threads):
                    tid = T.get_thread_binding()
                    vals = [T.alloc_var("float32") for _ in range(wpt_words * 2)]
                    for i in list(range(wpt_words)):
                        w = tid + i * threads
                        pair = T.Cast(
                            "float32x2",
                            T.reinterpret(x_ub[T.Ramp(2 * w, 1, 2)], "float16x2"),
                        )
                        v0 = T.extract_lane(pair, 0)
                        v1 = T.extract_lane(pair, 1)
                        vals[2 * i] = v0
                        vals[2 * i + 1] = v1
                        abs_ub[T.Ramp(2 * w, 1, 2)] = T.float32x2(
                            T.max(v0, -v0), T.max(v1, -v1)
                        )
                    T.sync_threads()
                    v4s = T.alloc_local((G // 4,), "float32x4")
                    base = tid * G
                    for t4 in T.unroll(G // 4):
                        v4s[t4] = abs_ub[T.Ramp(base + t4 * 4, 1, 4)]
                    m = T.alloc_var("float32", init=0.0)
                    for t4 in T.serial(G // 4):
                        m = T.max(m, T.extract_lane(v4s[t4], 0))
                        m = T.max(m, T.extract_lane(v4s[t4], 1))
                        m = T.max(m, T.extract_lane(v4s[t4], 2))
                        m = T.max(m, T.extract_lane(v4s[t4], 3))
                    scale_ub[tid] = m
                    T.sync_threads()
                    for i in list(range(wpt_words)):
                        w = tid + i * threads
                        p0 = 2 * w
                        p1 = p0 + 1
                        inv0 = T.float32(1.0) / T.max(scale_ub[p0 // G], T.float32(1e-6))
                        inv1 = T.float32(1.0) / T.max(scale_ub[p1 // G], T.float32(1e-6))
                        out_ub[p0] = T.Cast("float16", vals[2 * i] * inv0)
                        out_ub[p1] = T.Cast("float16", vals[2 * i + 1] * inv1)
                T.copy(out_ub, Out)

        return main

    if arm == "pack_own":
        # pack_x abs fill + vec reduce, then each thread scales its own
        # group with inv in register. Drops scale LDS/STS; reloads 16
        # halfs/group as float16x4 (64 warp LDS) for the mul.
        if G % 4 != 0:
            raise ValueError(f"pack_own needs G multiple of 4, got {G}")
        n_el = R * C
        n_words = n_el // 2
        wpt_words = n_words // threads
        n_groups = n_el // G
        if n_groups != threads:
            raise ValueError(
                f"pack_own wants one group per thread; n_groups={n_groups} threads={threads}"
            )
        if n_el % 2 != 0 or n_words % threads != 0:
            raise ValueError(f"pack_own needs even numel divisible by 2*threads; n_el={n_el}")

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                x_ub = T.alloc_shared((R * C,), "float16")
                out_ub = T.alloc_shared((R * C,), "float16")
                abs_ub = T.alloc_shared((R * C,), "float32")
                T.copy(X, x_ub)
                with T.SimtVF(threads=threads):
                    tid = T.get_thread_binding()
                    for i in list(range(wpt_words)):
                        w = tid + i * threads
                        pair = T.Cast(
                            "float32x2",
                            T.reinterpret(x_ub[T.Ramp(2 * w, 1, 2)], "float16x2"),
                        )
                        v0 = T.extract_lane(pair, 0)
                        v1 = T.extract_lane(pair, 1)
                        abs_ub[2 * w] = T.max(v0, -v0)
                        abs_ub[2 * w + 1] = T.max(v1, -v1)
                    T.sync_threads()
                    v4s = T.alloc_local((G // 4,), "float32x4")
                    base = tid * G
                    for t4 in T.unroll(G // 4):
                        v4s[t4] = abs_ub[T.Ramp(base + t4 * 4, 1, 4)]
                    m = T.alloc_var("float32", init=0.0)
                    for t4 in T.serial(G // 4):
                        m = T.max(m, T.extract_lane(v4s[t4], 0))
                        m = T.max(m, T.extract_lane(v4s[t4], 1))
                        m = T.max(m, T.extract_lane(v4s[t4], 2))
                        m = T.max(m, T.extract_lane(v4s[t4], 3))
                    inv = T.float32(1.0) / T.max(m, T.float32(1e-6))
                    for t4 in T.unroll(G // 4):
                        off = base + t4 * 4
                        x4 = T.Cast(
                            "float32x4",
                            T.reinterpret(x_ub[T.Ramp(off, 1, 4)], "float16x4"),
                        )
                        out_ub[off + 0] = T.Cast("float16", T.extract_lane(x4, 0) * inv)
                        out_ub[off + 1] = T.Cast("float16", T.extract_lane(x4, 1) * inv)
                        out_ub[off + 2] = T.Cast("float16", T.extract_lane(x4, 2) * inv)
                        out_ub[off + 3] = T.Cast("float16", T.extract_lane(x4, 3) * inv)
                T.copy(out_ub, Out)

        return main

    if arm == "tree":
        wpt = (R * C) // threads
        n_el = R * C

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                x_ub = T.alloc_shared((R, C), "float16")
                out_ub = T.alloc_shared((R, C), "float16")
                abs_ub = T.alloc_shared((n_el,), "float32")
                T.copy(X, x_ub)
                with T.SimtVF(threads=threads):
                    tid = T.get_thread_binding()
                    vals = [T.alloc_var("float32") for _ in range(wpt)]
                    running = [T.alloc_var("float32") for _ in range(wpt)]
                    # One coalesced load. The element stays in vals[k].
                    for k in list(range(wpt)):
                        p = tid + k * threads
                        vals[k] = T.Cast("float32", x_ub[p // C, p % C])
                        running[k] = T.max(vals[k], -vals[k])
                        abs_ub[p] = running[k]
                    T.sync_threads()
                    # Four neighbor steps. Lane t reads one earlier lane, not all G.
                    for stride in (1, 2, 4, 8):
                        for k in list(range(wpt)):
                            p = tid + k * threads
                            if tid % G >= stride:
                                running[k] = T.max(running[k], abs_ub[p - stride])
                                abs_ub[p] = running[k]
                        T.sync_threads()
                    for k in list(range(wpt)):
                        p = tid + k * threads
                        base = p - (tid % G)
                        inv = T.float32(1.0) / T.max(abs_ub[base + G - 1], T.float32(1e-6))
                        out_ub[p // C, p % C] = T.Cast("float16", vals[k] * inv)
                T.copy(out_ub, Out)

        return main

    if arm == "spill_dist":

        @T.prim_func
        def main(
            X: T.Tensor((R, C), "float16"),
            Out: T.Tensor((R, C), "float16"),
        ):
            with T.Kernel(1):
                x_ub = T.alloc_shared((R, C), "float16")
                out_ub = T.alloc_shared((R, C), "float16")
                # layout-transform spill: expand reduced [R,CG] → full [R,C]
                scale_ub = T.alloc_shared((R, C), "float32")
                T.copy(X, x_ub)
                with T.SimtVF(threads=threads):
                    sf_inv = T.alloc_fragment((R, CG), "float32")
                    for i, g in T.Parallel(R, CG):
                        m = T.alloc_var("float32", init=0.0)
                        for t in T.serial(G):
                            vv = T.Cast("float32", x_ub[i, g * G + t])
                            m = T.max(m, T.max(vv, -vv))
                        m = T.max(m, T.float32(1e-6))
                        sf_inv[i, g] = T.float32(1.0) / m
                    # expand each group scalar into G lanes (layout rehome)
                    for i, g in T.Parallel(R, CG):
                        s = T.alloc_var("float32")
                        s = sf_inv[i, g]
                        for t in T.serial(G):
                            scale_ub[i, g * G + t] = s
                    # consumer reloads VL-friendly scale_ub[i,j]
                    for i, j in T.Parallel(R, C):
                        s = T.alloc_var("float32")
                        s = scale_ub[i, j]
                        out_ub[i, j] = T.Cast(
                            "float16", T.Cast("float32", x_ub[i, j]) * s
                        )
                T.copy(out_ub, Out)

        return main

    # arm == "live" (default): sf_inv stays in fragment RF for consumer
    @T.prim_func
    def main(
        X: T.Tensor((R, C), "float16"),
        Out: T.Tensor((R, C), "float16"),
    ):
        with T.Kernel(1):
            x_ub = T.alloc_shared((R, C), "float16")
            out_ub = T.alloc_shared((R, C), "float16")
            T.copy(X, x_ub)
            with T.SimtVF(threads=threads):
                sf_inv = T.alloc_fragment((R, CG), "float32")
                for i, g in T.Parallel(R, CG):
                    m = T.alloc_var("float32", init=0.0)
                    for t in T.serial(G):
                        vv = T.Cast("float32", x_ub[i, g * G + t])
                        m = T.max(m, T.max(vv, -vv))
                    m = T.max(m, T.float32(1e-6))
                    sf_inv[i, g] = T.float32(1.0) / m
                # Parallel(R,CG)+serial(G) — avoid j//G InverseAffine layout bugs
                for i, g in T.Parallel(R, CG):
                    s = T.alloc_var("float32")
                    s = sf_inv[i, g]
                    for t in T.serial(G):
                        j = g * G + t
                        out_ub[i, j] = T.Cast(
                            "float16", T.Cast("float32", x_ub[i, j]) * s
                        )
            T.copy(out_ub, Out)

    return main


def main():
    import os

    set_out(os.environ.get("ST_SIMTVF_OUT", str(HERE / "compile-out")))
    boot()
    R = int(sys.argv[1]) if len(sys.argv) > 1 else 64
    C = int(sys.argv[2]) if len(sys.argv) > 2 else 128
    G = int(sys.argv[3]) if len(sys.argv) > 3 else 16
    threads = int(sys.argv[4]) if len(sys.argv) > 4 else 32
    arm = sys.argv[5] if len(sys.argv) > 5 else "live"
    if arm not in (
        "live",
        "spill_dist",
        "serial",
        "coalesced",
        "tree",
        "icache",
        "vec_reduce",
        "pack_x",
        "warp_reduce",
        "pack_x2",
        "pack_inv",
        "pack_own",
        "pack_abs",
    ):
        print(f"unknown arm {arm!r}", flush=True)
        return 2
    if C % G != 0:
        print(f"C={C} must be divisible by G={G}", flush=True)
        return 2
    tag = f"sv8_r{R}_c{C}_g{G}_t{threads}_{arm}"
    so = compile_prim(build_sv8(R, C, G, threads, arm), tag)
    print("SO", so) if so else None
    return 0 if so else 1


if __name__ == "__main__":
    raise SystemExit(main())
