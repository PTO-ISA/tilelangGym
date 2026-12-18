#!/usr/bin/env python3
"""ST-CF1V RF-RESIDENT — pure TileLang SIMD, VRF-carried scores (no SMEM_BAR).

Surface: ``T.SimdVF`` + ``tilelang.ascend.language.simd`` only
(``T.simd.vld`` / ``S.vcmps`` / ``S.vsel`` / ``T.simd.vsts`` / ``S.vdup`` /
``S.pset``). Same dialect as opmatch — not hand-written PTO, not ``T.vmi``.

High-level ``T.Parallel`` + ``T.Select`` on shared (KEEP / kill-direct) remats
scores and inserts ``RV_SMEM_BAR``; fragment is rejected under SimdVF. The
RF-resident schedule needs the TileLang SIMD intrinsic chain so ``v`` stays
in VRF across k.

K is written out (not ``T.serial`` / ``T.unroll``): eager SSA cannot rebind
``v`` across a TIR For frame. Thr scalars are hoisted once (avoids 256× SLDI).

Tags: cf1v_e{E}_k{K}_t{L}_rfres.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_pto_harness import boot, compile_prim, set_out  # noqa: E402

NEG = float(-3.402823e38)


def build_cf1v_rfres(E: int, K: int, lanes: int):
    import tilelang.ascend.language as T
    import tilelang.ascend.language.simd as S

    if K != 8:
        raise ValueError(f"rfres expands K=8 for SSA; got K={K}")

    VL = lanes
    NV = E // VL

    @T.prim_func
    def main(
        A: T.Tensor((E,), "float32"),
        Thresh: T.Tensor((K,), "float32"),
        Out: T.Tensor((E,), "float32"),
    ):
        with T.Kernel(1):
            s = T.alloc_shared((E,), "float32")
            thr_ub = T.alloc_shared((K,), "float32")
            out_ub = T.alloc_shared((E,), "float32")
            T.copy(A, s)
            T.copy(Thresh, thr_ub)
            with T.SimdVF(lanes=lanes):
                mask = S.pset(32)
                neg_b = S.vdup(T.float32(NEG), "float32", mask)
                t0 = thr_ub[0]
                t1 = thr_ub[1]
                t2 = thr_ub[2]
                t3 = thr_ub[3]
                t4 = thr_ub[4]
                t5 = thr_ub[5]
                t6 = thr_ub[6]
                t7 = thr_ub[7]
                for q in T.serial(NV):
                    v = T.simd.vld(s[q * VL], dist="NORM_B32")
                    p = S.vcmps(v, t0, op="gt")
                    v = S.vsel(neg_b, v, p)
                    p = S.vcmps(v, t1, op="gt")
                    v = S.vsel(neg_b, v, p)
                    p = S.vcmps(v, t2, op="gt")
                    v = S.vsel(neg_b, v, p)
                    p = S.vcmps(v, t3, op="gt")
                    v = S.vsel(neg_b, v, p)
                    p = S.vcmps(v, t4, op="gt")
                    v = S.vsel(neg_b, v, p)
                    p = S.vcmps(v, t5, op="gt")
                    v = S.vsel(neg_b, v, p)
                    p = S.vcmps(v, t6, op="gt")
                    v = S.vsel(neg_b, v, p)
                    p = S.vcmps(v, t7, op="gt")
                    v = S.vsel(neg_b, v, p)
                    T.simd.vsts(out_ub[q * VL], v)
            T.copy(out_ub, Out)

    return main


def main():
    import os

    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_rfres"))
    boot()
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    lanes = int(sys.argv[3]) if len(sys.argv) > 3 else 64
    tag = f"cf1v_e{E}_k{K}_t{lanes}_rfres"
    so = compile_prim(build_cf1v_rfres(E, K, lanes), tag, target="pto")
    if so is None:
        return 1
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
