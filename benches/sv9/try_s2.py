#!/usr/bin/env python3
"""Record one SV9W climb try (S2 store-hoist) and compare to the kept body.

Compiles sv9w_s2_gen.sv9w_s2_main, verifies bit-exact, records under npusim.
"""

from __future__ import annotations

import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parents[1]))

import numpy as np  # noqa: E402

from common_pto_harness import NEG, check_tilelang  # noqa: E402


def reference(scores: np.ndarray, k: int) -> np.ndarray:
    row = scores.copy()
    out = np.empty(k, dtype=np.int32)
    for i in range(k):
        mx = float(row.max())
        cand = np.where(row == mx)[0]
        w = int(cand.min())
        out[i] = w
        row[w] = NEG
    return out


def main() -> int:
    e, k = 256, 8
    rng = np.random.RandomState(2026)
    a = rng.uniform(-3, 3, e).astype(np.float32)
    golden = reference(a, k)
    run_dir = HERE / "runs" / "try-s2-hoist_store-e256-k8-t64-keep"
    run_dir.mkdir(parents=True, exist_ok=True)
    os.environ["ST_SIMTVF_OUT"] = str(run_dir / "build")
    import sv9w_s2_gen

    tag = "sv9w_s2_e256_k8_t64_keep"
    so = check_tilelang(sv9w_s2_gen.sv9w_s2_main, [a], golden, target="pto", run_dir=run_dir, tag=tag, atol=0, rtol=0)
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
