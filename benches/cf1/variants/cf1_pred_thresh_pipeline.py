#!/usr/bin/env python3
"""ST-CF1 WARP-PIPELINE — half-slab load, then K, then the other half.

Fused load+compare in one Parallel(E) compiled, but bisheng dropped
float2 packing (scalar LDS/STS) and the window went to 1001 vs Opmatch
620. This spelling keeps packed Parallel walks: thresholds first, then
the first 4 residents (Parallel(E/2)), unrolled k on that half, then
the remaining 4 residents and their k. Same owners as KEEP
(``t + i*threads``). Tags: cf1_e{E}_k{K}_t{T}_pipeline.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_asc_harness import NEG, boot, compile_prim, set_out  # noqa: E402


def build_cf1_pipeline(E: int, K: int, threads: int):
    import tilelang.ascend.language as T

    half = E // 2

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
            with T.SimtVF(threads=threads):
                a = T.alloc_fragment((half,), "float32")
                b = T.alloc_fragment((half,), "float32")
                thr_f = T.alloc_fragment((K,), "float32")
                for k in T.Parallel(K):
                    thr_f[k] = thr_ub[k]
                for i in T.Parallel(half):
                    a[i] = s[i]
                for k in T.unroll(K, explicit=True):
                    for i in T.Parallel(half):
                        if a[i] > thr_f[k]:
                            a[i] = NEG
                for i in T.Parallel(half):
                    b[i] = s[half + i]
                for k in T.unroll(K, explicit=True):
                    for i in T.Parallel(half):
                        if b[i] > thr_f[k]:
                            b[i] = NEG
                for i in T.Parallel(half):
                    out_ub[i] = a[i]
                for i in T.Parallel(half):
                    out_ub[half + i] = b[i]
            T.copy(out_ub, Out)

    return main


def main():
    import os

    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_pipeline"))
    boot()
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    threads = int(sys.argv[3]) if len(sys.argv) > 3 else 32
    tag = f"cf1_e{E}_k{K}_t{threads}_pipeline"
    so = compile_prim(build_cf1_pipeline(E, K, threads), tag, target="ascend")
    if so is None:
        return 1
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
