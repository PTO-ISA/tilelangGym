#!/usr/bin/env python3
"""ST-CF1 SELSAT — Opmatch issue shape with Select-fed FSETP/SEL band.

Same drained pre-band as Opmatch (float2 scores + thr_f in RF). The k loop
uses ``T.Select`` instead of divergent ``if``, matching the FSETP→SEL
microbench spelling (compare result is live into select) so dual-issue can
saturate without rematerializing loads (Serial's failure mode was
``thr_ub[k]`` from shared each round; here ``thr`` is already in RF).

Goal: keep Opmatch issue counts (64 LDS / 512 FSETP / 512 SEL / 32 STS) while
compressing FSETP/SEL Busy. Unique-N Case/Expected cannot reach ~0.5 at K=8
with 512 issues (see theoretical §2.1); this schedule chases the density
ceiling (~0.25 unique / issued C/E already >1).
Tags: cf1_e{E}_k{K}_t{T}_selsat.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_asc_harness import NEG, boot, compile_prim, set_out  # noqa: E402


def build_cf1_selsat(E: int, K: int, threads: int):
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
                for i in T.Parallel(E):
                    scores[i] = s[i]
                for k in T.Parallel(K):
                    thr_f[k] = thr_ub[k]
                for k in T.serial(K):
                    thr = thr_f[k]
                    for i in T.Parallel(E):
                        scores[i] = T.Select(scores[i] > thr, NEG, scores[i])
                for i in T.Parallel(E):
                    out_ub[i] = scores[i]
            T.copy(out_ub, Out)

    return main


def main():
    import os

    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_selsat"))
    boot()
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    threads = int(sys.argv[3]) if len(sys.argv) > 3 else 32
    tag = f"cf1_e{E}_k{K}_t{threads}_selsat"
    so = compile_prim(build_cf1_selsat(E, K, threads), tag, target="ascend")
    if so is None:
        return 1
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
