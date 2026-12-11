#!/usr/bin/env python3
"""Generate SV3d (SIMD PTO-DSL) PR9 running-IPC overlays from pulled opsim artifacts.

Fresh re-measure 2026-12-11 on pto-b10 (cann_91b3 / camodel vmi018 ptodsl).
Produces report/plots/<case>_running_ipc_pr9.png (+staged) for the SIMD arm.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))

from scripts.st_report.rolling_ipc import DEFAULT_W, build_from_artifacts  # noqa: E402

CASES = [
    ("sv3d_m24_vl64_k16_t32_keep", 24 * 64, "M24 VL64 K16 keep"),
    ("sv3d_m32_vl64_k16_t32_keep", 32 * 64, "M32 VL64 K16 keep (spilled)"),
    ("sv3d_m32_vl64_k16_t32_split_cm16", 32 * 64, "M32 VL64 K16 split_cm16"),
]


def main() -> int:
    W = DEFAULT_W
    out_dir = ROOT / "benches" / "sv3" / "report" / "plots"
    out_dir.mkdir(parents=True, exist_ok=True)
    ok = 0
    for tag, E, label in CASES:
        art_dir = ROOT / "benches" / "sv3" / "report" / "artifacts" / tag
        trace = art_dir / "trace.json"
        instr = art_dir / "instr_exe.csv"
        if not trace.is_file() or not instr.is_file():
            print(f"SKIP {tag}: missing {trace} / {instr}")
            continue
        stem = f"simd_dsl_{tag.replace('sv3d_', '').replace('_vl64_k16_t32', '').replace('_cm16', '')}"
        png = out_dir / f"{stem}_running_ipc_pr9.png"
        staged = out_dir / f"{stem}_running_ipc_pr9_staged.png"
        art = {
            "trace": str(trace),
            "instr_csv": str(instr),
            "E": float(E),
            "frontend": "simd",
        }
        title = f"SV3 / SIMD PTO-DSL ({label}) — running IPC (W=20)"
        try:
            res = build_from_artifacts(
                art,
                st_root=out_dir,
                repo_root=ROOT,
                W=W,
                out_png=png,
                title=title,
                E=float(E),
            )
            meta = res["meta"]
            print(
                f"{stem}: style={meta.get('plot_style')} mid_med={meta.get('mid_med_ipc')} "
                f"lanes={meta.get('lane_opcodes')} cov={meta.get('lane_coverage')} "
                f"vf_cyc={meta.get('vf_cyc')}"
            )
            # staged version
            art2 = dict(art)
            res2 = build_from_artifacts(
                art2,
                st_root=out_dir,
                repo_root=ROOT,
                W=W,
                out_png=staged,
                title=title + " — staged",
                E=float(E),
            )
            print(f"  staged: stages={len(res2['meta'].get('stages') or [])}")
            ok += 1
        except Exception as e:  # noqa: BLE001
            print(f"{stem}: FAIL {type(e).__name__}: {e}")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())