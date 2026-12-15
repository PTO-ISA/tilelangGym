#!/usr/bin/env python3
"""Numeric check for the SV9 TileLang twins (SIMT ascend / SIMD pto).

Compiles, launches on the camodel, and compares against the stable
min-index-on-ties top-K reference.

Usage: verify_twins.py simt|simd E K T ARM
"""

from __future__ import annotations

import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
WORK = HERE.parents[1]
sys.path.insert(0, str(WORK))

import numpy as np  # noqa: E402

from common_asc_harness import NEG, INT_MAX, check_tilelang  # noqa: E402


def reference(scores: np.ndarray, k: int) -> np.ndarray:
    row = scores.copy()
    out = np.empty(k, dtype=np.int32)
    for i in range(k):
        mx = float(row.max())
        cand = np.where(row == mx)[0]
        w = int(cand.min())  # stable: min index on ties
        out[i] = w
        row[w] = NEG
    return out


def main() -> int:
    mode, e_s, k_s, t_s, arm = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4]), sys.argv[5]
    E, K, T = int(e_s), int(k_s), int(t_s)
    rng = np.random.RandomState(2026)
    a = rng.uniform(-3, 3, E).astype(np.float32)
    golden = reference(a, K)
    run_dir = HERE / "runs" / f"verify-{mode}-e{E}-k{K}-t{T}-{arm}"
    tag = f"sv9{'v' if mode == 'simd' else ''}_e{E}_k{K}_t{T}_{arm}"

    if mode == "simt":
        from sv9_topk_e2e import build_sv9

        check_tilelang(build_sv9(E, K, T, arm), [a], golden, target="ascend", run_dir=run_dir, tag=tag, atol=0, rtol=0)
    elif mode == "simd":
        from sv9v_topk_e2e import build_sv9v

        check_tilelang(build_sv9v(E, K, 64, arm), [a], golden, target="pto", run_dir=run_dir, tag=tag, atol=0, rtol=0)
    else:
        print(f"unknown mode {mode}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
