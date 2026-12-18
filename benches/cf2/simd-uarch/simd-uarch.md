# CF2 SIMD single-opcode rates

Case: CF2 — remat + kill-in-shared (SIMD). Focus opcodes: `RV_VLD`,
`RV_VST`, `RV_VDUPS`, `RV_VCMP_LT`, `RV_VSEL`. Full vector length VL=64
(256 B per issue), no thread sweep. Chart cell = lanes 64 at **E = 2048**.

**Registry status.** `cce/techniques/simd-op-bursts.md` holds immediate-offset
`RV_VLDI` / `RV_VSTI` only. The kernel issues **register-offset** `RV_VLD` /
`RV_VST` plus `RV_VDUPS` / `RV_VCMP_LT` / `RV_VSEL` — no matching rows.
Those lines were climbed in the archived E = 256 pass as TileLang
`T.SimdVF` bodies (`pure_tl.py`, `runs/` under this folder) and are
**reused, not re-run**, for E = 2048 (same flavors, same VL). CF1's SIMD
uarch cites the same cells.

## Case config

| Op | Opcode | B or el / issue | Latency (measured) | Line |
| --- | --- | ---: | ---: | --- |
| VLD (reg-offset) | `RV_VLD` | 256 B | 10 | pops 1/cyc → ~225 B/cyc band |
| VST (reg-offset) | `RV_VST` | 256 B | 10 | pops 1/cyc → ~225 B/cyc band |
| VDUPS | `RV_VDUPS` | 64 el | 7 cyc/issue | 9.1 el/cyc |
| VCMP_LT | `RV_VCMP_LT` | 64 el | 9 | pops 1/cyc |
| VSEL | `RV_VSEL` | 64 el | 9 | pops 1/cyc |

Pop-and-latency term: `ceil(issues / pops) + latency − 1`.

## Climbed cells (archived E = 256 microbenches — reused)

| Op | NVEC | busy | model fit | Effective |
| --- | ---: | ---: | --- | ---: |
| RV_VLD | 64 | 73 | ceil(64/1)+9 = 73 | 224.7 B/cyc |
| RV_VST | 64 | 73 | same | ~225 B/cyc |
| RV_VDUPS | 8 (kernel k/Q shape) | 56 | 7 × 8 | 9.1 el/cyc |
| RV_VCMP_LT | 32 | 40 | ceil(32/1)+8 | band 51.2 el/cyc |
| RV_VSEL | 32 / 64 | — | same L=9 | band 51.2 el/cyc |

Plots under `plots/` (`vld-n64.png`, `vst-n64.png`, `vdups-n32.png`,
`vsel-n32.png`, …) are the archived climbs. Not re-drawn.

## Expected used in the theoretical file

For an I-issue band at the focus shape:

- VLD/VST band line (I issues of 256 B): `I × 256 / (I + 9)` B/cyc
  (≈ 204.8 B/cyc at I=36–40; ≈ 230 at I=256).
- VCMP/VSEL band line (I issues of 64 el): `I × 64 / (I + 8)` el/cyc
  (51.2 at I=32; 58.2 at I=256).
- VDUPS: 7.0 cyc/issue (9.1 el/cyc).

## Exploration (not re-run)

- Discarded `.asc` burst path — bisheng cannot emit register-offset UB
  loads/stores ("Unsupported Inst must be hoisted").
- Discarded flat VDUPS band — fuses into broadcast-load `RV_VLD`; the
  kernel's k/Q two-level shape is required.
