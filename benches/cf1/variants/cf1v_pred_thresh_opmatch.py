#!/usr/bin/env python3
"""ST-CF1V OPMATCHED — register-carried VLD→VCMP→VSEL chain (SIMD climb).

Raw T.simd surface so the loaded vector stays in a VMI register across the
compare and select: per (k, q) ONE vld (not the backend's two), vcmps vs
the scalar threshold, vsel with the NEG broadcast, vsts back.
Tags: cf1v_e{E}_k{K}_t{L}_opmatch.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_pto_harness import boot, compile_prim, set_out  # noqa: E402

NEG = float(-3.402823e38)


def build_cf1v_opmatch(E: int, K: int, lanes: int):
    import tilelang.ascend.language as T
    import tilelang.ascend.language.simd as S

    VL = lanes
    NV = E // VL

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
                scores = T.alloc_shared((E,), "float32")
                for i in T.Parallel(E):
                    scores[i] = s[i]
                mask = S.pset(32)
                neg_b = S.vdup(T.float32(NEG), "float32", mask)
                for k in T.serial(K):
                    thr = thr_ub[k]
                    for q in T.serial(NV):
                        v = T.simd.vld(scores[q * VL], dist="NORM_B32")
                        p = S.vcmps(v, thr, op="gt")
                        r = S.vsel(neg_b, v, p)
                        T.simd.vsts(scores[q * VL], r)
                for i in T.Parallel(E):
                    out_ub[i] = scores[i]
            T.copy(out_ub, Out)

    return main


def main():
    import os

    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_opmatch"))
    boot()
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    lanes = int(sys.argv[3]) if len(sys.argv) > 3 else 64
    tag = f"cf1v_e{E}_k{K}_t{lanes}_opmatch"
    so = compile_prim(build_cf1v_opmatch(E, K, lanes), tag, target="pto")
    if so is None:
        return 1
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
