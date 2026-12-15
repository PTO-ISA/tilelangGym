#!/usr/bin/env python3
"""ST-SV9W — Pure TileLang SIMD twin of SV9 (TopK e2e keep arm).

Drafted from the VMI twin ``sv9v_topk_e2e.py`` per other-mode.md: the SIMT
body is one lane on one element; here one 64-lane vector instruction owns
64 consecutive experts. Same math and IO as SIMT SV9 ``keep`` (stable
min-index-on-ties top-K).

Pure ``T.simd.*`` spelling (no VMI): one ``T.SimdVF()`` region. The E
scores live in UB and are held across K in one named vector register per
64-expert strip (``alloc_local``): per K iteration a within-strip
cross-lane max (vcmax) folded across strips (vmax), broadcast (vdupv),
vector-vs-vector compare/select (vcmp/vsel on INT_MAX), within-strip
cross-lane min (vcmin) folded across strips (vmin), one scalar store,
then kill the winner by selecting NEG_INF. All K-loop data stays in
registers — no UB load-store-reload inside the loop. Strip bodies are
straight-line (PTO vector stores need constant register slots); the
E=256 four-strip spelling below is generated once into ``sv9w_gen.py``
by ``--gen`` and imported on the run path.

Usage: sv9w_topk_e2e.py [--gen] [E] [K] [lanes] [arm]
Tags: ``sv9w_e{E}_k{K}_t{L}_{arm}``.
"""
from __future__ import annotations

import os
import sys
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from common_pto_harness import NEG, INT_MAX, boot, compile_prim, set_out  # noqa: E402

HERE = Path(__file__).resolve().parent
GEN = HERE / "sv9w_gen.py"


def _gen_module(strips: int) -> str:
    header = '''"""Generated straight-line SIMD spelling for SV9W. Do not edit by hand."""
from __future__ import annotations

import numpy as np

import tilelang.ascend.language as T

NEG = np.float32(-3.402823e38).item()
INT_MAX = 0x7FFFFFFF

'''
    init_lines = []
    for m in range(strips):
        init_lines += [
            f"    sv[{m}] = T.simd.vld(s[{m} * 64])",
            f"    iv[{m}] = T.simd.vadd(T.simd.vdup({m} * 64, \"int32\"), arange)",
        ]
    kloop_lines = [
        "    for k in T.serial(num_topk):",
        "        acc = T.alloc_var(\"float32x64\", init=T.simd.vcmax(sv[0], mask))",
    ]
    for m in range(1, strips):
        kloop_lines.append(f"        acc = T.simd.vmax(acc, T.simd.vcmax(sv[{m}], mask), mask)")
    kloop_lines += [
        "        top_b = T.simd.vdupv(acc)",
        "        gmin = T.alloc_var(\"int32x64\", init=int_max)",
    ]
    for m in range(strips):
        kloop_lines += [
            f"        eq{m} = T.simd.vcmp(sv[{m}], top_b, mask, \"eq\")",
            f"        cand{m} = T.simd.vsel(iv[{m}], int_max, eq{m})",
            f"        gmin = T.simd.vmin(gmin, T.simd.vcmin(cand{m}, mask), mask)",
        ]
    kloop_lines += [
        "        win_b = T.simd.vdupv(gmin)",
        "        T.simd.vsts(idx_ub[k], win_b, one)",
    ]
    for m in range(strips):
        kloop_lines += [
            f"        eqw{m} = T.simd.vcmp(iv[{m}], win_b, mask, \"eq\")",
            f"        sv[{m}] = T.simd.vsel(neg_inf, sv[{m}], eqw{m})",
        ]

    body = f'''

@T.macro
def init_regs(mask, s, sv, iv, arange):
{chr(10).join(init_lines)}


@T.macro
def kloop(mask, one, neg_inf, int_max, sv, iv, idx_ub, num_topk: T.const):
{chr(10).join(kloop_lines)}


@T.prim_func
def sv9w_main(A: T.Tensor((256,), "float32"), IdxOut: T.Tensor((8,), "int32")):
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
            sv = T.alloc_local(({strips},), "float32x64")
            iv = T.alloc_local(({strips},), "int32x64")
            init_regs(mask, s, sv, iv, arange)
            kloop(mask, one, neg_inf, int_max, sv, iv, idx_ub, 8)
        T.copy(idx_ub, IdxOut)
'''
    return header + body


def ensure_gen(strips: int) -> None:
    GEN.write_text(_gen_module(strips))


def main():
    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_parallel"))
    boot()
    E = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    K = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    lanes = int(sys.argv[3]) if len(sys.argv) > 3 else 64
    arm = sys.argv[4] if len(sys.argv) > 4 else "keep"
    if arm != "keep" or (E, K) != (256, 8):
        print("sv9w generated spelling covers E=256 K=8 keep only", flush=True)
        return 2
    ensure_gen(4)
    sys.path.insert(0, str(HERE))
    import sv9w_gen

    tag = f"sv9w_e{E}_k{K}_t{lanes}_{arm}"
    so = compile_prim(sv9w_gen.sv9w_main, tag, target="pto")
    if so is None:
        return 1
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
