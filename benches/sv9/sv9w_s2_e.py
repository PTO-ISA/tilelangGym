#!/usr/bin/env python3
"""Generate an S2 (store-hoist) SV9W spelling for any (strips, K) and record it.

S2 = winners held in wout[0..K-1] vector registers, drained after the
rounds; rounds written straight-line (constant vector slots, PTO).
Covers E = strips*64, K = 8 (drain length follows K).
Usage: sv9w_s2_e.py E K   (E in {512,1024,2048} -> strips {8,16,32})
"""
from __future__ import annotations

import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parents[1]))

import numpy as np  # noqa: E402

from common_pto_harness import NEG, INT_MAX, boot, check_tilelang, set_out  # noqa: E402


def build_s2(strips: int, num_topk: int = 8):
    import tilelang.ascend.language as T

    e = strips * 64

    init_lines = []
    for m in range(strips):
        init_lines += [
            f"    sv[{m}] = T.simd.vld(s[{m} * 64])",
            f"    iv[{m}] = T.simd.vadd(T.simd.vdup({m} * 64, \"int32\"), arange)",
        ]
    round_lines = [
        "    acc = T.alloc_var(\"float32x64\", init=T.simd.vcmax(sv[0], mask))",
    ]
    for m in range(1, strips):
        round_lines.append(f"    acc = T.simd.vmax(acc, T.simd.vcmax(sv[{m}], mask), mask)")
    round_lines.append("    top_b = T.simd.vdupv(acc)")
    round_lines.append("    gmin = T.alloc_var(\"int32x64\", init=int_max)")
    for m in range(strips):
        round_lines += [
            f"    eq{m} = T.simd.vcmp(sv[{m}], top_b, mask, \"eq\")",
            f"    cand{m} = T.simd.vsel(iv[{m}], int_max, eq{m})",
            f"    gmin = T.simd.vmin(gmin, T.simd.vcmin(cand{m}, mask), mask)",
        ]
    round_lines.append("    wout[k] = T.simd.vdupv(gmin)")
    for m in range(strips):
        round_lines += [
            f"    eqw{m} = T.simd.vcmp(iv[{m}], wout[k], mask, \"eq\")",
            f"    sv[{m}] = T.simd.vsel(neg_inf, sv[{m}], eqw{m})",
        ]
    drain_lines = [f"    T.simd.vsts(idx_ub[{k}], wout[{k}], one)" for k in range(num_topk)]

    body = f'''

@T.macro
def init_regs(mask, s, sv, iv, arange):
{chr(10).join(init_lines)}


@T.macro
def round_hoist(mask, neg_inf, int_max, sv, iv, wout, k: T.const):
{chr(10).join(round_lines)}


@T.macro
def drain_winners(one, wout, idx_ub):
{chr(10).join(drain_lines)}


@T.prim_func
def sv9w_s2_main(A: T.Tensor(({e},), "float32"), IdxOut: T.Tensor(({num_topk},), "int32")):
    with T.Kernel(1):
        s = T.alloc_shared(({e},), "float32")
        idx_ub = T.alloc_shared(({num_topk},), "int32")
        T.copy(A, s)
        with T.SimdVF():
            mask = T.simd.pset(32)
            one = T.simd.pset(32, "PAT_VL1")
            arange = T.simd.vci(0, "int32")
            neg_inf = T.simd.vdup(NEG, "float32")
            int_max = T.simd.vdup(INT_MAX, "int32")
            sv = T.alloc_local(({strips},), "float32x64")
            iv = T.alloc_local(({strips},), "int32x64")
            wout = T.alloc_local(({num_topk},), "int32x64")
            init_regs(mask, s, sv, iv, arange)
'''
    for k in range(num_topk):
        body += f"            round_hoist(mask, neg_inf, int_max, sv, iv, wout, {k})\n"
    body += "            drain_winners(one, wout, idx_ub)\n        T.copy(idx_ub, IdxOut)\n"
    return body


def write_gen(strips: int, num_topk: int) -> Path:
    mod_path = HERE / f"sv9w_s2_e{strips * 64}_gen.py"
    mod_path.write_text(
        '"""Generated S2 SV9W spelling (store-hoist, straight-line). Do not edit by hand."""\n'
        "from __future__ import annotations\n\n"
        "import numpy as np\n\n"
        "import tilelang.ascend.language as T\n\n"
        "NEG = np.float32(-3.402823e38).item()\n"
        "INT_MAX = 0x7FFFFFFF\n\n"
        + build_s2(strips, num_topk)
    )
    return mod_path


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
    e = int(sys.argv[1]) if len(sys.argv) > 1 else 256
    k = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    assert e % 64 == 0, "E must be a multiple of 64"
    strips = e // 64
    rng = np.random.RandomState(2026)
    a = rng.uniform(-3, 3, e).astype(np.float32)
    golden = reference(a, k)

    write_gen(strips, k)
    import importlib.util

    spec = importlib.util.spec_from_file_location(
        f"sv9w_s2_e{e}_gen", HERE / f"sv9w_s2_e{e}_gen.py"
    )
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    prim = mod.sv9w_s2_main

    set_out(os.environ.get("ST_SIMTVF_OUT", "/tmp/st_simtvf_parallel"))
    boot()
    run_dir = HERE / "runs" / f"rec-simd-s2-e{e}-k{k}-t64-keep"
    run_dir.mkdir(parents=True, exist_ok=True)
    os.environ["ST_SIMTVF_OUT"] = str(run_dir / "build")
    tag = f"sv9w_s2_e{e}_k{k}_t64_keep"
    so = check_tilelang(prim, [a], golden, target="pto", run_dir=run_dir, tag=tag, atol=0, rtol=0)
    print("SO", so)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
