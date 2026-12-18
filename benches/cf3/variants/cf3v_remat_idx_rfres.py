#!/usr/bin/env python3
"""ST-CF3V RFRES — CF1 RFRES spelling adapted to index kill (ReCalc).

Per vector: one VLD, remat lane indices once, K hard-unrolled VCMPS/VSEL
on the VRF-resident score, one VST. Victims + NEG hoisted. No shared-stash
reload, no SMEM_BAR. Tags: cf3v_e{E}_k{K}_t{L}_rfres.
"""
from __future__ import annotations

import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_pto_harness import boot, compile_prim, set_out  # noqa: E402

NEG = float(-3.402823e38)


def build_cf3v_rfres(E: int, K: int, lanes: int):
    import tilelang.ascend.language as T
    import tilelang.ascend.language.simd as S

    if K != 8:
        raise ValueError(f"rfres expands K=8 for SSA; got K={K}")

    VL = lanes
    NV = E // VL

    @T.prim_func
    def main(
        A: T.Tensor((E,), "float32"),
        Victim: T.Tensor((K,), "int32"),
        Out: T.Tensor((E,), "float32"),
    ):
        with T.Kernel(1):
            s = T.alloc_shared((E,), "float32")
            vic_ub = T.alloc_shared((K,), "int32")
            out_ub = T.alloc_shared((E,), "float32")
            T.copy(A, s)
            T.copy(Victim, vic_ub)
            with T.SimdVF(lanes=lanes):
                mask = S.pset(32)
                neg_b = S.vdup(T.float32(NEG), "float32", mask)
                arange = T.simd.vci(0, "int32")
                v0 = vic_ub[0]
                v1 = vic_ub[1]
                v2 = vic_ub[2]
                v3 = vic_ub[3]
                v4 = vic_ub[4]
                v5 = vic_ub[5]
                v6 = vic_ub[6]
                v7 = vic_ub[7]
                for q in T.serial(NV):
                    vec = T.simd.vld(s[q * VL], dist="NORM_B32")
                    idx = T.simd.vadd(T.simd.vdup(q * VL, "int32"), arange)
                    p = S.vcmps(idx, v0, op="eq")
                    vec = S.vsel(neg_b, vec, p)
                    p = S.vcmps(idx, v1, op="eq")
                    vec = S.vsel(neg_b, vec, p)
                    p = S.vcmps(idx, v2, op="eq")
                    vec = S.vsel(neg_b, vec, p)
                    p = S.vcmps(idx, v3, op="eq")
                    vec = S.vsel(neg_b, vec, p)
                    p = S.vcmps(idx, v4, op="eq")
                    vec = S.vsel(neg_b, vec, p)
                    p = S.vcmps(idx, v5, op="eq")
                    vec = S.vsel(neg_b, vec, p)
                    p = S.vcmps(idx, v6, op="eq")
                    vec = S.vsel(neg_b, vec, p)
                    p = S.vcmps(idx, v7, op="eq")
                    vec = S.vsel(neg_b, vec, p)
                    T.simd.vsts(out_ub[q * VL], vec)
            T.copy(out_ub, Out)

    return main


def main():
    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_rfres_v"))
    boot()
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    lanes = int(sys.argv[3]) if len(sys.argv) > 3 else 64
    tag = f"cf3v_e{E}_k{K}_t{lanes}_rfres"
    so = compile_prim(build_cf3v_rfres(E, K, lanes), tag, target="pto")
    print("SO", so) if so else None
    return 0 if so else 1


if __name__ == "__main__":
    raise SystemExit(main())
