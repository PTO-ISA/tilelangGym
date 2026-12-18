#!/usr/bin/env python3
"""ST-CF1 THRPIPE — scores first, then pipelined thr load vs compare/sel.

1. Coalesced Parallel load of all scores into fragments.
2. Prolog: load thr[0].
3. Steady: for k in 0..K-2: prefetch thr[k+1], then FSETP/SEL with thr[k]
   (hope the next thr LDS overlaps the compare band).
4. Epilog: last k's compare/sel; store-back.

Probe — compare VF to Opmatch 620. Tags: cf1_e{E}_k{K}_t{T}_thrpipe.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))

from common_asc_harness import NEG, boot, compile_prim, set_out  # noqa: E402


def build_cf1_thrpipe(E: int, K: int, threads: int):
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
            with T.SimtVF(threads=threads):
                scores = T.alloc_fragment((E,), "float32")
                # Two 1-element fragments (Ascend only allows fragment[0]).
                # Scalar lets cannot cross the k-loop region.
                thr_cur = T.alloc_fragment((1,), "float32")
                thr_nxt = T.alloc_fragment((1,), "float32")
                # 1) all scores into RF (coalesced Parallel)
                for i in T.Parallel(E):
                    scores[i] = s[i]
                # 2) prolog: first threshold
                thr_cur[0] = thr_ub[0]
                # 3) steady: prefetch thr[k+1], then compare with thr[k]
                for k in T.serial(K - 1):
                    thr_nxt[0] = thr_ub[k + 1]
                    for i in T.Parallel(E):
                        if scores[i] > thr_cur[0]:
                            scores[i] = NEG
                    thr_cur[0] = thr_nxt[0]
                # 4) epilog: last threshold already in thr_cur
                for i in T.Parallel(E):
                    if scores[i] > thr_cur[0]:
                        scores[i] = NEG
                for i in T.Parallel(E):
                    out_ub[i] = scores[i]
            T.copy(out_ub, Out)

    return main


def main():
    import os

    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_thrpipe"))
    boot()
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 2048
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    threads = int(sys.argv[3]) if len(sys.argv) > 3 else 256
    tag = f"cf1_e{E}_k{K}_t{threads}_thrpipe"
    so = compile_prim(build_cf1_thrpipe(E, K, threads), tag, target="ascend")
    if so is None:
        return 1
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
