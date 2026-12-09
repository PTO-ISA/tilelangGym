#!/usr/bin/env python3
"""ST-SV8V — SIMD baseline for the SIMT case-3 broadcast.

Same math and same tensors as the SIMT body:
  Out[R, C] fp16 = X * sf_inv[i, j // G]
  sf_inv[i, g] = 1 / max(absmax(X[i, g*G:(g+1)*G]), 1e-6)

The PTO backend vectorizes a contiguous lane axis. The group elements are
packed into xt[t, n] with n = i*(C/G)+g, so one lane owns one group.
T.reduce_absmax folds that group, then each element is multiplied by the
reciprocal. Lanes stay 64. Defaults: R=64, C=128, G=16.
"""
from __future__ import annotations

import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

from harness import boot, compile_prim, set_out  # noqa: E402


def build_sv8v(R: int, C: int, G: int, lanes: int, arm: str):
    import tilelang.ascend.language as T

    del arm  # one SIMD spelling; the SIMT file still has live and spill_dist
    if lanes != 64:
        raise ValueError(f"SIMD baseline lanes are 64, got {lanes}")
    CG = C // G
    N = R * CG

    @T.prim_func
    def main(
        X: T.Tensor((R, C), "float16"),
        Out: T.Tensor((R, C), "float16"),
    ):
        with T.Kernel(1):
            x_ub = T.alloc_shared((R, C), "float16")
            out_ub = T.alloc_shared((R, C), "float16")
            # xt[t, n] holds group element t of group n. n = i*CG + g.
            xt = T.alloc_shared((G, N), "float32")
            yt = T.alloc_shared((G, N), "float32")
            scale = T.alloc_shared((N,), "float32")
            T.copy(X, x_ub)
            for i in T.serial(R):
                for g in T.serial(CG):
                    for t in T.serial(G):
                        xt[t, i * CG + g] = T.Cast("float32", x_ub[i, g * G + t])
            with T.SimdVF(lanes=64):
                T.reduce_absmax(xt, scale, dim=0)
                for n in T.Parallel(N):
                    inv = T.float32(1.0) / T.max(scale[n], T.float32(1e-6))
                    for t in T.serial(G):
                        yt[t, n] = xt[t, n] * inv
            for i in T.serial(R):
                for g in T.serial(CG):
                    for t in T.serial(G):
                        out_ub[i, g * G + t] = T.Cast("float16", yt[t, i * CG + g])
            T.copy(out_ub, Out)

    return main


def main():
    set_out(os.environ.get("ST_SIMTVF_OUT", str(HERE / "compile-out")))
    boot()
    R = int(sys.argv[1]) if len(sys.argv) > 1 else 64
    C = int(sys.argv[2]) if len(sys.argv) > 2 else 128
    G = int(sys.argv[3]) if len(sys.argv) > 3 else 16
    lanes = int(sys.argv[4]) if len(sys.argv) > 4 else 64
    arm = sys.argv[5] if len(sys.argv) > 5 else "live"
    if arm not in ("live", "spill_dist"):
        print(f"unknown arm {arm!r}; use live|spill_dist", flush=True)
        return 2
    if C % G != 0:
        print(f"C={C} must be divisible by G={G}", flush=True)
        return 2
    tag = f"sv8v_r{R}_c{C}_g{G}_t{lanes}_{arm}"
    so = compile_prim(build_sv8v(R, C, G, lanes, arm), tag, target="pto")
    print("SO", so) if so else None
    return 0 if so else 1


if __name__ == "__main__":
    raise SystemExit(main())
