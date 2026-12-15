#!/usr/bin/env python3
"""Climb try: K-unroll for the SV9 SIMT kept schedule (t32).

Base (sv9_topk_e2e.py, arm ``keep``) runs ``for k in T.serial(K)``; the
lowered CCE carries a per-round branch tail (BRANCH + IADD_I + ISETP_I +
LEA + PLOP3) whose taken-branch stall cost 8x13 ticks in the kept trace
(VF 1103, ticks 174-249-296-... round skeleton).

This spelling writes the 8 rounds straight-line with a ``T.unroll``-style
macro: same math per round (reduce_max -> cand select -> reduce_min ->
store -> kill), no loop. Winners still store straight to ``idx_ub[k]``
(constant k per straight-line round kills the per-round LEA too).
Only covers E=256 K=8 (the focus shape).
"""
from __future__ import annotations

import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
WORK = HERE.parents[1]
sys.path.insert(0, str(WORK))

from common_asc_harness import NEG, INT_MAX, boot, compile_prim, set_out  # noqa: E402


def build_sv9_unroll(num_experts: int = 256, num_topk: int = 8, threads: int = 32):
    import tilelang.ascend.language as T

    @T.macro
    def round_body(scores, idxs, idx_cand, amax, best, s, idx_ub, k: T.const):
        T.reduce_max(scores, amax)
        for i in T.Parallel(num_experts):
            if scores[i] == amax[0]:
                idx_cand[i] = idxs[i]
            else:
                idx_cand[i] = INT_MAX
        T.reduce_min(idx_cand, best)
        idx_ub[k] = best[0]
        for i in T.Parallel(num_experts):
            if idxs[i] == best[0]:
                scores[i] = NEG

    @T.prim_func
    def main(
        A: T.Tensor((num_experts,), "float32"),
        IdxOut: T.Tensor((num_topk,), "int32"),
    ):
        with T.Kernel(1):
            s = T.alloc_shared((num_experts,), "float32")
            idx_ub = T.alloc_shared((num_topk,), "int32")
            T.copy(A, s)
            with T.SimtVF(threads=threads):
                scores = T.alloc_fragment((num_experts,), "float32")
                idxs = T.alloc_fragment((num_experts,), "int32")
                idx_cand = T.alloc_fragment((num_experts,), "int32")
                amax = T.alloc_fragment((1,), "float32")
                best = T.alloc_fragment((1,), "int32")
                for i in T.Parallel(num_experts):
                    scores[i] = s[i]
                    idxs[i] = i
                round_body(scores, idxs, idx_cand, amax, best, s, idx_ub, 0)
                round_body(scores, idxs, idx_cand, amax, best, s, idx_ub, 1)
                round_body(scores, idxs, idx_cand, amax, best, s, idx_ub, 2)
                round_body(scores, idxs, idx_cand, amax, best, s, idx_ub, 3)
                round_body(scores, idxs, idx_cand, amax, best, s, idx_ub, 4)
                round_body(scores, idxs, idx_cand, amax, best, s, idx_ub, 5)
                round_body(scores, idxs, idx_cand, amax, best, s, idx_ub, 6)
                round_body(scores, idxs, idx_cand, amax, best, s, idx_ub, 7)
            T.copy(idx_ub, IdxOut)

    return main


def main() -> int:
    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_parallel"))
    boot()
    so = compile_prim(build_sv9_unroll(), "sv9_e256_k8_t32_keep_unroll", target="ascend")
    if so is None:
        return 1
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
