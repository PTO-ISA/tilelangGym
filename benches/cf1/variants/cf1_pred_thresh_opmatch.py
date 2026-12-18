#!/usr/bin/env python3
"""ST-CF1 OPMATCHED — thresholds drained to fragments, clean FSETP/SEL band.

Base (divergent if) keeps score residents in registers but re-loads the
scalar threshold from shared memory inside every k-round. The winning
single-op FSETP/SEL band runs on register values with nothing else in the
band (op-bursts.md act-8 cells). This spelling hoists all K threshold
loads into one drained pre-band, so the k loop holds only the
compare/select pairs on fragment residents — the op-matched direction.
Tags: cf1_e{E}_k{K}_t{T}_opmatch.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_asc_harness import NEG, boot, compile_prim, set_out  # noqa: E402


def build_cf1_opmatch(E: int, K: int, threads: int):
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
                thr_f = T.alloc_fragment((K,), "float32")
                # drained pre-band: scores and all K thresholds to registers
                for i in T.Parallel(E):
                    scores[i] = s[i]
                for k in T.Parallel(K):
                    thr_f[k] = thr_ub[k]
                # k loop: only FSETP/SEL pairs on register residents
                for k in T.serial(K):
                    thr = thr_f[k]
                    for i in T.Parallel(E):
                        if scores[i] > thr:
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
    tag = f"cf1_e{E}_k{K}_t{threads}_opmatch"
    so = compile_prim(build_cf1_opmatch(E, K, threads), tag, target="ascend")
    if so is None:
        return 1
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
