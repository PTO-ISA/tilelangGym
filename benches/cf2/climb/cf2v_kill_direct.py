#!/usr/bin/env python3
"""CF2 climb try — SIMD kill-direct (Op-matched, no remat round-trip).

Base (cf2v) lowers each pass as: scores[i] = s[i] (VLD+VST round-trip into a
scratch shared region) then s[i] = Select(scores[i] > thr, NEG, s[i]). The
trace shows 68 RV_VST issues where the math names 36 — the round-trip doubles
store traffic.

This try kills straight out of the shared home: s[i] = Select(s[i] > thr,
NEG, s[i]) — the CF1v keep shape. Publish copy unchanged.

Usage: cf2v_kill_direct.py <E> <K> <lanes> <run_dir>
Compile + golden-gate only; recording goes through ../run_case.py record.
"""
from __future__ import annotations

import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASE = HERE.parent
WORK = CASE.parents[1]
for _p in (str(WORK), str(CASE)):
    if _p not in sys.path:
        sys.path.insert(0, _p)

from common_pto_harness import boot, check_tilelang  # noqa: E402
from run_case import make_data  # noqa: E402

NEG = float(-3.402823e38)


def build_kill_direct(E: int, K: int, lanes: int):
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
                        # kill in place: no scores scratch, no remat round-trip
                        s[i] = T.Select(s[i] > thr, T.float32(NEG), s[i])
                for i in T.Parallel(E):
                    out_ub[i] = s[i]
            T.copy(out_ub, Out)

    return main


def main() -> int:
    E, K, lanes, run_dir = int(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3]), sys.argv[4]
    boot()
    prim = build_kill_direct(E, K, lanes)
    scores, thresh, golden = make_data(E, K)
    tag = f"killdirect-e{E}-k{K}-t{lanes}-simd"
    so = check_tilelang(
        prim, [scores, thresh], golden,
        target="pto", run_dir=Path(run_dir), tag=tag, atol=1e-5, rtol=1e-5,
    )
    print(f"COMPILED {tag} so={so}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
