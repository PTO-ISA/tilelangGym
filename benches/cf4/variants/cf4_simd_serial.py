"""CF4 SIMD Serial — one multiply pass, then a select pass."""
from __future__ import annotations


def build(E: int, lanes: int):
    import tilelang.ascend.language as T
    import tilelang.ascend.language.simd as S

    nvec = E // lanes

    @T.prim_func
    def main(
        A: T.Tensor((E,), "float32"),
        Scale: T.Tensor((E,), "float32"),
        Lo: T.Tensor((1,), "float32"),
        Hi: T.Tensor((1,), "float32"),
        Y: T.Tensor((E,), "float32"),
    ):
        with T.Kernel(1):
            a_ub = T.alloc_shared((E,), "float32")
            sc_ub = T.alloc_shared((E,), "float32")
            lo_ub = T.alloc_shared((1,), "float32")
            hi_ub = T.alloc_shared((1,), "float32")
            y_ub = T.alloc_shared((E,), "float32")
            T.copy(A, a_ub)
            T.copy(Scale, sc_ub)
            T.copy(Lo, lo_ub)
            T.copy(Hi, hi_ub)
            with T.SimdVF(lanes=lanes):
                mask = S.pset(32)
                lo_b = S.vdup(lo_ub[0], "float32", mask)
                hi_b = S.vdup(hi_ub[0], "float32", mask)
                for q in T.serial(nvec):
                    x = T.simd.vld(a_ub[q * lanes], dist="NORM_B32")
                    sc = T.simd.vld(sc_ub[q * lanes], dist="NORM_B32")
                    T.simd.vsts(y_ub[q * lanes], S.vmul(x, sc, mask))
                for q in T.serial(nvec):
                    x = T.simd.vld(a_ub[q * lanes], dist="NORM_B32")
                    fat = T.simd.vld(y_ub[q * lanes], dist="NORM_B32")
                    mid = S.vsel(lo_b, fat, S.vcmp(x, lo_b, mask, "lt"))
                    y = S.vsel(hi_b, mid, S.vcmp(x, hi_b, mask, "gt"))
                    T.simd.vsts(y_ub[q * lanes], y)
            T.copy(y_ub, Y)

    return main
