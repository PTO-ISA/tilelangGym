#!/usr/bin/env python3
"""Numeric check for the SV9W pure-SIMD twin (E=256, K=8, keep)."""

from __future__ import annotations

import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parents[1]))

import numpy as np  # noqa: E402

from common_asc_harness import NEG, check_tilelang  # noqa: E402


def reference(scores: np.ndarray, k: int) -> np.ndarray:
    row = scores.copy()
    out = np.empty(k, dtype=np.int32)
    for i in range(k):
        mx = float(row.max())
        cand = np.where(row == mx)[0]
        out[i] = int(cand.min())
        row[int(cand.min())] = NEG
    return out


def main() -> int:
    rng = np.random.RandomState(2026)
    a = rng.uniform(-3, 3, 256).astype(np.float32)
    golden = reference(a, 8)
    run_dir = HERE / "runs" / "verify-simd-e256-k8-t64-keep"
    check_tilelang(
        sv9w_build(), [a], golden, target="pto", run_dir=run_dir, tag="sv9w_e256_k8_t64_keep", atol=0, rtol=0
    )
    return 0


def sv9w_build():
    import sv9w_gen

    return sv9w_gen.sv9w_main


if __name__ == "__main__":
    raise SystemExit(main())
