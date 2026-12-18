#!/usr/bin/env python3
"""ST-CF3V OPMATCHED — keep score vectors in regs across K (agreed piece).

Base reloads scores from shared every k (320 RV_VLD). This spelling loads
each VL=64 vector once into a local vector register, remats lane indices
once, then for each k only VCMP/VSEL on those regs, and stores once.
Slab of 8 vectors at a time (512 els) to stay under the VR ceiling; four
slabs cover E=2048. Tags: cf3v_e{E}_k{K}_t{L}_opmatch.
"""
from __future__ import annotations

import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_pto_harness import boot, compile_prim, set_out  # noqa: E402

NEG = float(-3.402823e38)


def build_cf3v_opmatch(E: int, K: int, lanes: int):
    import tilelang.ascend.language as T

    VL = lanes
    assert E % VL == 0
    NV = E // VL
    # 8 vectors × 64 = 512 els per slab; fits comfortably in VRs
    SLAB = 8
    assert NV % SLAB == 0
    NSLAB = NV // SLAB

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
                mask = T.simd.pset(32)
                neg_b = T.simd.vdup(T.float32(NEG), "float32")
                arange = T.simd.vci(0, "int32")
                sv = T.alloc_local((SLAB,), "float32x64")
                iv = T.alloc_local((SLAB,), "int32x64")
                for slab in T.serial(NSLAB):
                    base = slab * SLAB
                    # preload this slab's scores + lane indices once
                    sv[0] = T.simd.vld(s[(base + 0) * VL])
                    iv[0] = T.simd.vadd(T.simd.vdup((base + 0) * VL, "int32"), arange)
                    sv[1] = T.simd.vld(s[(base + 1) * VL])
                    iv[1] = T.simd.vadd(T.simd.vdup((base + 1) * VL, "int32"), arange)
                    sv[2] = T.simd.vld(s[(base + 2) * VL])
                    iv[2] = T.simd.vadd(T.simd.vdup((base + 2) * VL, "int32"), arange)
                    sv[3] = T.simd.vld(s[(base + 3) * VL])
                    iv[3] = T.simd.vadd(T.simd.vdup((base + 3) * VL, "int32"), arange)
                    sv[4] = T.simd.vld(s[(base + 4) * VL])
                    iv[4] = T.simd.vadd(T.simd.vdup((base + 4) * VL, "int32"), arange)
                    sv[5] = T.simd.vld(s[(base + 5) * VL])
                    iv[5] = T.simd.vadd(T.simd.vdup((base + 5) * VL, "int32"), arange)
                    sv[6] = T.simd.vld(s[(base + 6) * VL])
                    iv[6] = T.simd.vadd(T.simd.vdup((base + 6) * VL, "int32"), arange)
                    sv[7] = T.simd.vld(s[(base + 7) * VL])
                    iv[7] = T.simd.vadd(T.simd.vdup((base + 7) * VL, "int32"), arange)
                    for k in T.serial(K):
                        v = vic_ub[k]
                        eq0 = T.simd.vcmps(iv[0], v, mask, "eq")
                        sv[0] = T.simd.vsel(neg_b, sv[0], eq0)
                        eq1 = T.simd.vcmps(iv[1], v, mask, "eq")
                        sv[1] = T.simd.vsel(neg_b, sv[1], eq1)
                        eq2 = T.simd.vcmps(iv[2], v, mask, "eq")
                        sv[2] = T.simd.vsel(neg_b, sv[2], eq2)
                        eq3 = T.simd.vcmps(iv[3], v, mask, "eq")
                        sv[3] = T.simd.vsel(neg_b, sv[3], eq3)
                        eq4 = T.simd.vcmps(iv[4], v, mask, "eq")
                        sv[4] = T.simd.vsel(neg_b, sv[4], eq4)
                        eq5 = T.simd.vcmps(iv[5], v, mask, "eq")
                        sv[5] = T.simd.vsel(neg_b, sv[5], eq5)
                        eq6 = T.simd.vcmps(iv[6], v, mask, "eq")
                        sv[6] = T.simd.vsel(neg_b, sv[6], eq6)
                        eq7 = T.simd.vcmps(iv[7], v, mask, "eq")
                        sv[7] = T.simd.vsel(neg_b, sv[7], eq7)
                    T.simd.vsts(out_ub[(base + 0) * VL], sv[0])
                    T.simd.vsts(out_ub[(base + 1) * VL], sv[1])
                    T.simd.vsts(out_ub[(base + 2) * VL], sv[2])
                    T.simd.vsts(out_ub[(base + 3) * VL], sv[3])
                    T.simd.vsts(out_ub[(base + 4) * VL], sv[4])
                    T.simd.vsts(out_ub[(base + 5) * VL], sv[5])
                    T.simd.vsts(out_ub[(base + 6) * VL], sv[6])
                    T.simd.vsts(out_ub[(base + 7) * VL], sv[7])
            T.copy(out_ub, Out)

    return main


def main():
    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_opmatch_v"))
    boot()
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    lanes = int(sys.argv[3]) if len(sys.argv) > 3 else 64
    tag = f"cf3v_e{E}_k{K}_t{lanes}_opmatch"
    so = compile_prim(build_cf3v_opmatch(E, K, lanes), tag, target="pto")
    print("SO", so) if so else None
    return 0 if so else 1


if __name__ == "__main__":
    raise SystemExit(main())
