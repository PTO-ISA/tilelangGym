#!/usr/bin/env python3
"""ST-CF3 SERIAL — remat_idx, staged Select bands (climb Serial direction).

Same math as original/cf3_remat_idx.py, but the k-loop uses T.Select instead
of a divergent `if`. Stages stay: preload scores once, dense compare/select
per k, store once. Tags: cf3_e{E}_k{K}_t{T}_serial.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_asc_harness import NEG, boot, compile_prim, set_out  # noqa: E402


def build_cf3_serial(E: int, K: int, threads: int):
    import tilelang.ascend.language as T

    @T.prim_func
    def main(
        A: T.Tensor((E,), "float32"),
        Victim: T.Tensor((K,), "int32"),
        Out: T.Tensor((E,), "float32"),
    ):
        with T.Kernel(1):
            s = T.alloc_shared((E,), "float32")
            vic_ub = T.alloc_shared((K,), "int32")
            out_ub = T.alloc_shared((E,), "float32")
            T.copy(A, s)
            T.copy(Victim, vic_ub)
            with T.SimtVF(threads=threads):
                scores = T.alloc_fragment((E,), "float32")
                for i in T.Parallel(E):
                    scores[i] = s[i]
                for k in T.serial(K):
                    v = vic_ub[k]
                    for i in T.Parallel(E):
                        scores[i] = T.Select(i == v, T.float32(NEG), scores[i])
                for i in T.Parallel(E):
                    out_ub[i] = scores[i]
            T.copy(out_ub, Out)

    return main


def main():
    import os

    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_serial"))
    boot()
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    threads = int(sys.argv[3]) if len(sys.argv) > 3 else 32
    tag = f"cf3_e{E}_k{K}_t{threads}_serial"
    so = compile_prim(build_cf3_serial(E, K, threads), tag, target="ascend")
    if so is None:
        return 1
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
