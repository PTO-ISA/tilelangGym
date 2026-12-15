#!/usr/bin/env python3
"""Numeric check for the sv9_unroll climb try (same contract as verify_twins.py simt).

Usage: verify_unroll.py
"""
from __future__ import annotations

import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
WORK = HERE.parents[1]
sys.path.insert(0, str(WORK))

import numpy as np  # noqa: E402

from common_asc_harness import NEG, check_tilelang  # noqa: E402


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
    E, K, T = 256, 8, 32
    rng = np.random.RandomState(2026)
    a = rng.uniform(-3, 3, E).astype(np.float32)
    golden = reference(a, K)
    run_dir = HERE / "runs" / "verify-simt-e256-k8-t32-keep-unroll"
    from sv9_unroll_gen import build_sv9_unroll
    check_tilelang(build_sv9_unroll(), [a], golden, target="ascend", run_dir=run_dir, tag="sv9_e256_k8_t32_keep_unroll", atol=0, rtol=0)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
