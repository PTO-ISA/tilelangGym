"""S2 spelling for SV9W: winners held in registers, stored once after the loop.

Diff vs the kept spelling (sv9w_gen.py): the per-round
``T.simd.vsts(idx_ub[k], win_b, one)`` and its SMEM_BAR serialization are
gone from the K loop; each round's ``win_b`` vector is kept in a local
vector register ``wout[k]`` and all 8 are scalar-stored after the loop.
Fully straight-line (PTO requires constant vector-register slots), so the
8 rounds and the drain are written out. Only covers E=256 K=8.
"""
from __future__ import annotations

import numpy as np

import tilelang.ascend.language as T

NEG = np.float32(-3.402823e38).item()
INT_MAX = 0x7FFFFFFF


@T.macro
def init_regs(mask, s, sv, iv, arange):
    sv[0] = T.simd.vld(s[0 * 64])
    iv[0] = T.simd.vadd(T.simd.vdup(0 * 64, "int32"), arange)
    sv[1] = T.simd.vld(s[1 * 64])
    iv[1] = T.simd.vadd(T.simd.vdup(1 * 64, "int32"), arange)
    sv[2] = T.simd.vld(s[2 * 64])
    iv[2] = T.simd.vadd(T.simd.vdup(2 * 64, "int32"), arange)
    sv[3] = T.simd.vld(s[3 * 64])
    iv[3] = T.simd.vadd(T.simd.vdup(3 * 64, "int32"), arange)


@T.macro
def round_hoist(mask, neg_inf, int_max, sv, iv, wout, k: T.const):
    acc = T.alloc_var("float32x64", init=T.simd.vcmax(sv[0], mask))
    acc = T.simd.vmax(acc, T.simd.vcmax(sv[1], mask), mask)
    acc = T.simd.vmax(acc, T.simd.vcmax(sv[2], mask), mask)
    acc = T.simd.vmax(acc, T.simd.vcmax(sv[3], mask), mask)
    top_b = T.simd.vdupv(acc)
    gmin = T.alloc_var("int32x64", init=int_max)
    eq0 = T.simd.vcmp(sv[0], top_b, mask, "eq")
    cand0 = T.simd.vsel(iv[0], int_max, eq0)
    gmin = T.simd.vmin(gmin, T.simd.vcmin(cand0, mask), mask)
    eq1 = T.simd.vcmp(sv[1], top_b, mask, "eq")
    cand1 = T.simd.vsel(iv[1], int_max, eq1)
    gmin = T.simd.vmin(gmin, T.simd.vcmin(cand1, mask), mask)
    eq2 = T.simd.vcmp(sv[2], top_b, mask, "eq")
    cand2 = T.simd.vsel(iv[2], int_max, eq2)
    gmin = T.simd.vmin(gmin, T.simd.vcmin(cand2, mask), mask)
    eq3 = T.simd.vcmp(sv[3], top_b, mask, "eq")
    cand3 = T.simd.vsel(iv[3], int_max, eq3)
    gmin = T.simd.vmin(gmin, T.simd.vcmin(cand3, mask), mask)
    # S2: keep the winner; no UB store inside the loop
    wout[k] = T.simd.vdupv(gmin)
    eqw0 = T.simd.vcmp(iv[0], wout[k], mask, "eq")
    sv[0] = T.simd.vsel(neg_inf, sv[0], eqw0)
    eqw1 = T.simd.vcmp(iv[1], wout[k], mask, "eq")
    sv[1] = T.simd.vsel(neg_inf, sv[1], eqw1)
    eqw2 = T.simd.vcmp(iv[2], wout[k], mask, "eq")
    sv[2] = T.simd.vsel(neg_inf, sv[2], eqw2)
    eqw3 = T.simd.vcmp(iv[3], wout[k], mask, "eq")
    sv[3] = T.simd.vsel(neg_inf, sv[3], eqw3)


@T.macro
def drain_winners(one, wout, idx_ub):
    T.simd.vsts(idx_ub[0], wout[0], one)
    T.simd.vsts(idx_ub[1], wout[1], one)
    T.simd.vsts(idx_ub[2], wout[2], one)
    T.simd.vsts(idx_ub[3], wout[3], one)
    T.simd.vsts(idx_ub[4], wout[4], one)
    T.simd.vsts(idx_ub[5], wout[5], one)
    T.simd.vsts(idx_ub[6], wout[6], one)
    T.simd.vsts(idx_ub[7], wout[7], one)


@T.prim_func
def sv9w_s2_main(A: T.Tensor((256,), "float32"), IdxOut: T.Tensor((8,), "int32")):
    with T.Kernel(1):
        s = T.alloc_shared((256,), "float32")
        idx_ub = T.alloc_shared((8,), "int32")
        T.copy(A, s)
        with T.SimdVF():
            mask = T.simd.pset(32)
            one = T.simd.pset(32, "PAT_VL1")
            arange = T.simd.vci(0, "int32")
            neg_inf = T.simd.vdup(NEG, "float32")
            int_max = T.simd.vdup(INT_MAX, "int32")
            sv = T.alloc_local((4,), "float32x64")
            iv = T.alloc_local((4,), "int32x64")
            wout = T.alloc_local((8,), "int32x64")
            init_regs(mask, s, sv, iv, arange)
            round_hoist(mask, neg_inf, int_max, sv, iv, wout, 0)
            round_hoist(mask, neg_inf, int_max, sv, iv, wout, 1)
            round_hoist(mask, neg_inf, int_max, sv, iv, wout, 2)
            round_hoist(mask, neg_inf, int_max, sv, iv, wout, 3)
            round_hoist(mask, neg_inf, int_max, sv, iv, wout, 4)
            round_hoist(mask, neg_inf, int_max, sv, iv, wout, 5)
            round_hoist(mask, neg_inf, int_max, sv, iv, wout, 6)
            round_hoist(mask, neg_inf, int_max, sv, iv, wout, 7)
            drain_winners(one, wout, idx_ub)
        T.copy(idx_ub, IdxOut)
