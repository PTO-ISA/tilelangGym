"""One SIMD opcode at lanes 64. The vector length is the full pipe, N=4096."""

from __future__ import annotations

import sys
from pathlib import Path

CASE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(CASE))

import numpy as np

import harness  # noqa: E402

N = 4096
LANES = 64


def build(op: str):
    import tilelang.ascend.language as T

    two = op == "vmax"
    red = op == "vred"

    @T.prim_func
    def main_one(X: T.Tensor((N,), "float32"), Out: T.Tensor((N,), "float32")):
        with T.Kernel(1):
            x = T.alloc_shared((N,), "float32")
            y = T.alloc_shared((N,), "float32")
            T.copy(X, x)
            with T.SimdVF(lanes=LANES):
                for i in T.Parallel(N):
                    if op == "vld":
                        y[i] = x[i]
                    elif op == "vst":
                        y[i] = T.float32(1.0)
                    elif op == "vabs":
                        y[i] = T.abs(x[i])
                    elif op == "vfloor":
                        y[i] = T.max(x[i], T.float32(1e-6))
                    elif op == "vdiv":
                        y[i] = T.float32(1.0) / x[i]
                    elif op == "vmul":
                        y[i] = x[i] * x[i]
                    else:
                        y[i] = x[i]
            T.copy(y, Out)

    @T.prim_func
    def main_two(
        X: T.Tensor((N,), "float32"),
        Z: T.Tensor((N,), "float32"),
        Out: T.Tensor((N,), "float32"),
    ):
        with T.Kernel(1):
            x = T.alloc_shared((N,), "float32")
            z = T.alloc_shared((N,), "float32")
            y = T.alloc_shared((N,), "float32")
            T.copy(X, x)
            T.copy(Z, z)
            with T.SimdVF(lanes=LANES):
                for i in T.Parallel(N):
                    y[i] = T.max(x[i], z[i])
            T.copy(y, Out)

    @T.prim_func
    def main_red(X: T.Tensor((2, N), "float32"), Out: T.Tensor((N,), "float32")):
        with T.Kernel(1):
            x = T.alloc_shared((2, N), "float32")
            y = T.alloc_shared((N,), "float32")
            T.copy(X, x)
            with T.SimdVF(lanes=LANES):
                T.reduce_max(x, y, dim=0)
            T.copy(y, Out)

    if red:
        return main_red
    return main_two if two else main_one


def golden(op: str, x: np.ndarray, z: np.ndarray | None = None) -> np.ndarray:
    if op == "vst":
        return np.ones_like(x)
    if op == "vabs":
        return np.abs(x)
    if op == "vmax":
        return np.maximum(x, z)
    if op == "vred":
        return np.max(x, axis=0)
    if op == "vfloor":
        return np.maximum(x, np.float32(1e-6))
    if op == "vdiv":
        return np.float32(1.0) / x
    if op == "vmul":
        return x * x
    return x.copy()


def main(argv: list[str]) -> int:
    op = argv[0]
    run = Path(argv[1])
    rng = np.random.RandomState(8)
    shape = (2, N) if op == "vred" else (N,)
    x = rng.uniform(0.5, 3.0, shape).astype(np.float32)
    z = rng.uniform(0.5, 3.0, N).astype(np.float32)
    inputs = [x, z] if op == "vmax" else [x]
    harness.check_tilelang(
        build(op),
        inputs,
        golden(op, x, z),
        target="pto",
        run_dir=run,
        tag=f"simd-{op}",
        atol=1e-4,
        rtol=1e-4,
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
