#!/usr/bin/env python3
"""ST-CF1V LOCAL — scores in alloc_local under SimdVF (no shared → no SMEM_BAR).

``alloc_fragment`` is rejected by VerifyParallelToPTO under SimdVF. Ordinary
``local`` is allowed. Drain scores to local, k-outer Select, write out.

Tags: cf1v_e{E}_k{K}_t{L}_frag (name kept; storage is local).
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_pto_harness import boot, compile_prim, set_out  # noqa: E402

NEG = float(-3.402823e38)


def build_cf1v_frag(E: int, K: int, lanes: int):
    import tilelang.ascend.language as T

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
                scores = T.alloc_local((E,), "float32")
                thr_f = T.alloc_local((K,), "float32")
                for i in T.Parallel(E):
                    scores[i] = s[i]
                for k in T.serial(K):
                    thr_f[k] = thr_ub[k]
                for k in T.serial(K):
                    thr = thr_f[k]
                    for i in T.Parallel(E):
                        scores[i] = T.Select(scores[i] > thr, T.float32(NEG), scores[i])
                for i in T.Parallel(E):
                    out_ub[i] = scores[i]
            T.copy(out_ub, Out)

    return main


def main():
    import os

    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_frag"))
    boot()
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    lanes = int(sys.argv[3]) if len(sys.argv) > 3 else 64
    tag = f"cf1v_e{E}_k{K}_t{lanes}_frag"
    so = compile_prim(build_cf1v_frag(E, K, lanes), tag, target="pto")
    if so is None:
        return 1
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
