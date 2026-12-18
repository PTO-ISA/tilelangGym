#!/usr/bin/env python3
"""ST-CF1V SERIAL — thresh kill, staged bands (SIMD climb Serial direction).

Same math/KEEP as cf1v, restructured: preload all 4 vectors once, per k one
VDUPS + one dense compare/select band over the 4 stash vectors (one VLD per
vector per k, not two), one store band at the end. Kills the per-(k,q)
double load the base carries.
Tags: cf1v_e{E}_k{K}_t{L}_serial.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_pto_harness import boot, compile_prim, set_out  # noqa: E402

NEG = float(-3.402823e38)


def build_cf1v_serial(E: int, K: int, lanes: int):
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
                scores = T.alloc_shared((E,), "float32")
                for i in T.Parallel(E):
                    scores[i] = s[i]
                for k in T.serial(K):
                    thr = thr_ub[k]
                    for i in T.Parallel(E):
                        scores[i] = T.Select(scores[i] > thr, NEG, scores[i])
                for i in T.Parallel(E):
                    out_ub[i] = scores[i]
            T.copy(out_ub, Out)

    return main


def main():
    import os

    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_serial_v"))
    boot()
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    lanes = int(sys.argv[3]) if len(sys.argv) > 3 else 64
    tag = f"cf1v_e{E}_k{K}_t{lanes}_serial"
    so = compile_prim(build_cf1v_serial(E, K, lanes), tag, target="pto")
    if so is None:
        return 1
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
