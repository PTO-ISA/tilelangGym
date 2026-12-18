#!/usr/bin/env python3
"""ST-CF3 OPMATCHED — victims drained to fragment, clean ISETP/SEL band.

Base reloads Victim[k] from shared inside every k-round. The winning
ISETP/SEL microbench runs on register values. This spelling hoists all K
victim loads into one drained pre-band so the k loop holds only
compare/select on fragment residents (divergent `if`, which beat Select
at Serial). Tags: cf3_e{E}_k{K}_t{T}_opmatch.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_asc_harness import NEG, boot, compile_prim, set_out  # noqa: E402


def build_cf3_opmatch(E: int, K: int, threads: int):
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
                vic_f = T.alloc_fragment((K,), "int32")
                for i in T.Parallel(E):
                    scores[i] = s[i]
                for k in T.Parallel(K):
                    vic_f[k] = vic_ub[k]
                for k in T.serial(K):
                    v = vic_f[k]
                    for i in T.Parallel(E):
                        if i == v:
                            scores[i] = NEG
                for i in T.Parallel(E):
                    out_ub[i] = scores[i]
            T.copy(out_ub, Out)

    return main


def main():
    import os

    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_opmatch"))
    boot()
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    threads = int(sys.argv[3]) if len(sys.argv) > 3 else 32
    tag = f"cf3_e{E}_k{K}_t{threads}_opmatch"
    so = compile_prim(build_cf3_opmatch(E, K, threads), tag, target="ascend")
    if so is None:
        return 1
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
