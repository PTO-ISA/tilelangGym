#!/usr/bin/env python3
"""ST-CF1 SERIAL — thresh kill, staged bands (climb Serial direction).

Same math and KEEP semantics as cf1_pred_thresh_keep, but the k loop is
restructured into stages: preload scores once, per k a dense compare/
select band over the residents (no interleaved re-load), store once.
The band spelling follows cce/examples/fsetp/schedule-2.asc: the compare
feeds the select, so both must issue; the select result is the stored
value (live).
Tags: cf1_e{E}_k{K}_t{T}_serial.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_asc_harness import NEG, boot, compile_prim, set_out  # noqa: E402


def build_cf1_serial(E: int, K: int, threads: int):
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
                # stage 1: one preload band, all residents
                for i in T.Parallel(E):
                    scores[i] = s[i]
                # stage 2: per k, one dense compare/select band — the band
                # holds only FSETP/SEL pairs on RF residents (no re-load)
                for k in T.serial(K):
                    thr = thr_ub[k]
                    for i in T.Parallel(E):
                        scores[i] = T.Select(scores[i] > thr, NEG, scores[i])
                # stage 3: one store band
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
    tag = f"cf1_e{E}_k{K}_t{threads}_serial"
    so = compile_prim(build_cf1_serial(E, K, threads), tag, target="ascend")
    if so is None:
        return 1
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
