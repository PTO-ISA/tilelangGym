#!/usr/bin/env python3
"""ST-CF1V KILL-DIRECT — no shared scores scratch (cut SMEM_BAR / remat).

KEEP allocates ``scores = alloc_shared(E)`` inside SimdVF, copy-in from ``s``,
then per-(k,q) VLD→VCMP→VSEL→VST on that stash. That rematerializes scores
every k and inserts ``RV_SMEM_BAR`` around shared VLD/VST.

This spelling kills in place on the home buffer ``s`` (CF2 kill-direct /
CF1v shape without the scratch): ``s[i] = Select(s[i] > thr, NEG, s[i])``.
Tags: cf1v_e{E}_k{K}_t{L}_killdirect.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_pto_harness import boot, compile_prim, set_out  # noqa: E402

NEG = float(-3.402823e38)


def build_cf1v_killdirect(E: int, K: int, lanes: int):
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
                for k in T.serial(K):
                    thr = thr_ub[k]
                    for i in T.Parallel(E):
                        s[i] = T.Select(s[i] > thr, T.float32(NEG), s[i])
                for i in T.Parallel(E):
                    out_ub[i] = s[i]
            T.copy(out_ub, Out)

    return main


def main():
    import os

    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_killdirect"))
    boot()
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    lanes = int(sys.argv[3]) if len(sys.argv) > 3 else 64
    tag = f"cf1v_e{E}_k{K}_t{lanes}_killdirect"
    so = compile_prim(build_cf1v_killdirect(E, K, lanes), tag, target="pto")
    if so is None:
        return 1
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
