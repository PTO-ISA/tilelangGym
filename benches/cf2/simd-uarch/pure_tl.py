#!/usr/bin/env python3
"""CF2 SIMD single-op bursts — TileLang T.SimdVF bodies (registry-sanctioned
shape for opcodes the bisheng .asc path cannot express).

The CF2 kernel issues RV_VLD / RV_VST (register-offset UB loads/stores) and
RV_VDUPS / RV_VCMP_LT / RV_VSEL; none has a registry row, and the .asc path
cannot emit the register-offset flavor ("Unsupported Inst must be hoisted").
Per cce/examples/simd/README.md ("Reference pure-op loop") the pure bands run
as TileLang bodies: one T.SimdVF region per arm, correctness-gated, recorded.

Arms:
  vld    N-element load band            -> RV_VLD (VST sink keeps loads live)
  vst    N-element store band           -> RV_VST (one preload VLD)
  vdups  per-segment scalar broadcast   -> RV_SLDI + RV_VDUPS pairs (VST sink)
  vsel   compare feeds select, per seg  -> RV_VCMP_LT + RV_VSEL (the kernel pair)

Usage: pure_tl.py <arm> <nvec> <run_dir>
       N = nvec * 64 (full vector length, lanes=64). nvec = band issues.
"""

from __future__ import annotations

import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
WORK = HERE.parents[2]
for _p in (str(WORK),):
    if _p not in sys.path:
        sys.path.insert(0, _p)

from common_pto_harness import boot, check_tilelang  # noqa: E402

NEG = -3.402823e38
VL = 64


def build(arm: str, nvec: int):
    import tilelang.ascend.language as T

    n = nvec * VL

    if arm in ("vld", "vst"):
        @T.prim_func
        def main(X: T.Tensor((n,), "float32"), Out: T.Tensor((n,), "float32")):
            with T.Kernel(1):
                x = T.alloc_shared((n,), "float32")
                y = T.alloc_shared((n,), "float32")
                T.copy(X, x)
                with T.SimdVF(lanes=VL):
                    for i in T.Parallel(n):
                        if arm == "vld":
                            y[i] = x[i]                      # load band
                        else:
                            y[i] = T.float32(1.0)            # store band
                T.copy(y, Out)
        return main

    if arm == "vdups":
        # The kernel's exact broadcast shape: the scalar loads ONCE per outer
        # iteration and stays live in a scalar register; the broadcast issues
        # per inner iteration (Q=4, as in the remat kernel's k/q loops).
        # Adjacent load+broadcast per segment fuses into the broadcast-load
        # flavor (RV_VLD binary 0x002000c8) and no RV_VDUPS issues at all.
        Q = 4
        groups = nvec // Q

        @T.prim_func
        def main(X: T.Tensor((groups,), "float32"), Out: T.Tensor((n,), "float32")):
            with T.Kernel(1):
                x = T.alloc_shared((groups,), "float32")
                y = T.alloc_shared((n,), "float32")
                T.copy(X, x)
                with T.SimdVF(lanes=VL):
                    for k in T.serial(groups):
                        t = x[k]
                        for q in T.serial(Q):
                            for i in T.Parallel(VL):
                                y[(k * Q + q) * VL + i] = t
                T.copy(y, Out)
        return main

    if arm == "vsel":
        # The kernel pair: a > b compare feeds the select per segment.
        @T.prim_func
        def main(X: T.Tensor((2 * n,), "float32"), Out: T.Tensor((n,), "float32")):
            with T.Kernel(1):
                x = T.alloc_shared((2 * n,), "float32")
                y = T.alloc_shared((n,), "float32")
                T.copy(X, x)
                with T.SimdVF(lanes=VL):
                    for i in T.Parallel(n):
                        y[i] = T.Select(x[i] > x[n + i], T.float32(NEG), x[i])
                T.copy(y, Out)
        return main

    raise SystemExit(f"unknown arm {arm}")


def golden(arm: str, nvec: int):
    import numpy as np

    n = nvec * VL
    rng = np.random.RandomState(2026)
    if arm == "vld":
        x = rng.uniform(-3, 3, n).astype(np.float32)
        return [x], x.copy()
    if arm == "vst":
        x = rng.uniform(-3, 3, n).astype(np.float32)
        return [x], np.ones(n, np.float32)
    if arm == "vdups":
        scalars = rng.uniform(-3, 3, nvec // 4).astype(np.float32)
        g = np.repeat(scalars, 4 * VL)
        return [scalars], g
    if arm == "vsel":
        x = rng.uniform(-3, 3, 2 * n).astype(np.float32)
        g = np.where(x[:n] > x[n:], np.float32(NEG), x[:n])
        return [x], g
    raise SystemExit(f"unknown arm {arm}")


def main() -> int:
    arm, nvec, run_dir = sys.argv[1], int(sys.argv[2]), sys.argv[3]
    boot()
    prim = build(arm, nvec)
    inputs, g = golden(arm, nvec)
    tag = f"{arm}-n{nvec}"
    so = check_tilelang(
        prim, inputs, g,
        target="pto", run_dir=Path(run_dir), tag=tag, atol=1e-5, rtol=1e-5,
    )
    print(f"COMPILED {tag} so={so}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
