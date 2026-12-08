"""One SV8 launch: compile, check the golden, leave kernel.so in the run directory.

Usage: run_one.py simt|simd|ptodsl R C G threads arm run_dir
``record_one.sh`` is the study entry. It picks the interpreter and the recorder.
"""

from __future__ import annotations

import sys
from pathlib import Path

CASE = Path(__file__).resolve().parent
sys.path.insert(0, str(CASE))

import harness  # noqa: E402
import numpy as np  # noqa: E402


def _inputs(R: int, C: int, dtype):
    rng = np.random.RandomState(8)
    return rng.uniform(-3, 3, (R, C)).astype(dtype)


def main(argv: list[str]) -> int:
    if len(argv) != 7:
        print("usage: run_one.py simt|simd|ptodsl R C G threads arm run_dir", file=sys.stderr)
        return 2
    mode, r_s, c_s, g_s, t_s, arm, run_s = argv
    R, C, G, threads = int(r_s), int(c_s), int(g_s), int(t_s)
    run_dir = Path(run_s)
    if arm not in (
        "live",
        "spill_dist",
        "serial",
        "coalesced",
        "tree",
        "icache",
        "vec_reduce",
        "pack_x",
        "warp_reduce",
        "warp_reduce2",
        "warp_reduce3",
        "warp_g64",
        "pack_x2",
        "pack_inv",
        "pack_own",
        "pack_abs",
    ):
        print(f"unknown arm {arm}", file=sys.stderr)
        return 2
    if C % G != 0:
        print(f"C={C} must be divisible by G={G}", file=sys.stderr)
        return 2
    tag = f"{mode}-{arm}-r{R}c{C}g{G}-t{threads}"
    run_dir.mkdir(parents=True, exist_ok=True)

    if mode == "simt":
        from sv8_case3_bcast import build_sv8

        x = _inputs(R, C, np.float16)
        golden = harness.reference(x, R, C, G).astype(np.float16)
        harness.check_tilelang(
            build_sv8(R, C, G, threads, arm),
            [x],
            golden,
            target="ascend",
            run_dir=run_dir,
            tag=tag,
            atol=1e-2,
            rtol=1e-2,
        )
        return 0
    if mode == "simd":
        from sv8v_case3_bcast import build_sv8v

        x = _inputs(R, C, np.float16)
        golden = harness.reference(x, R, C, G).astype(np.float16)
        harness.check_tilelang(
            build_sv8v(R, C, G, threads, arm),
            [x],
            golden,
            target="pto",
            run_dir=run_dir,
            tag=tag,
            atol=1e-2,
            rtol=1e-2,
        )
        return 0
    if mode == "ptodsl":
        from sv8d_case3_bcast import _ARM_BUILDERS

        if C % 64 != 0 or 64 % G != 0:
            print(f"PTO-DSL needs C multiple of 64 and G dividing 64; got C={C} G={G}", file=sys.stderr)
            return 2
        x = _inputs(R, C, np.float32)
        golden = harness.reference(x, R, C, G)
        harness.check_ptodsl(_ARM_BUILDERS[arm](R, C, G), [x], golden, run_dir=run_dir, tag=tag)
        return 0
    print(f"unknown mode {mode}", file=sys.stderr)
    return 2


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
