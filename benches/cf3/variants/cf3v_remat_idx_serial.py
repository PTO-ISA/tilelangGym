#!/usr/bin/env python3
"""ST-CF3V SERIAL — remat_idx, staged Select bands (SIMD climb Serial).

Same math as original/cf3v_remat_idx.py. Base already uses Select; this body
is the explicit Serial spelling (preload / per-k Select / store) so the climb
can measure whether the lowering matches Base byte-for-byte.
Tags: cf3v_e{E}_k{K}_t{L}_serial.
"""
from __future__ import annotations

import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_pto_harness import boot, compile_prim, set_out  # noqa: E402

NEG = float(-3.402823e38)


def build_cf3v_serial(E: int, K: int, lanes: int):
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
            with T.SimdVF(lanes=lanes):
                scores = T.alloc_shared((E,), "float32")
                # stage 1: preload
                for i in T.Parallel(E):
                    scores[i] = s[i]
                # stage 2: per k, dense compare/select band
                for k in T.serial(K):
                    v = vic_ub[k]
                    for i in T.Parallel(E):
                        scores[i] = T.Select(i == v, T.float32(NEG), scores[i])
                # stage 3: store
                for i in T.Parallel(E):
                    out_ub[i] = scores[i]
            T.copy(out_ub, Out)

    return main


def main():
    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_serial_v"))
    boot()
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    lanes = int(sys.argv[3]) if len(sys.argv) > 3 else 64
    tag = f"cf3v_e{E}_k{K}_t{lanes}_serial"
    so = compile_prim(build_cf3v_serial(E, K, lanes), tag, target="pto")
    print("SO", so) if so else None
    return 0 if so else 1


if __name__ == "__main__":
    raise SystemExit(main())
