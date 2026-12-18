# CF2 SIMT single-opcode rates

Case: CF2 — remat + kill-in-shared (SIMT). Focus opcodes: `SIMT_LDS`,
`SIMT_FSETP`, `SIMT_STS`. Shared chart thread: **256** — the best thread at
**E = 2048** (VF 2946). No SEL in the Base remat body (the `if` lowers to a
predicated store); climb schedules that if-convert (regkeep) also quote SEL.

**All matching cells cited, not re-run.** Same opcodes as CF1 KEEP; CF1's
`simt-uarch.md` and the registry (`cce/techniques/op-bursts.md`) are the
sources. Chart-thread validations from the archived E = 256 pass
(`runs/lds-s2-t256/`, etc.) still stand and are not repeated.

## Case config

| Op | dtype | width / warp issue | Active cyc | Registry line @ t256 |
| --- | --- | --- | ---: | --- |
| LDS | fp32 (LDS.b32) | 128 B | 27–29 | **76.38 B/cyc** (size cell) |
| FSETP | fp32 compare | 32 el | 8 | **25.60 el/cyc** (Schedule 2) |
| STS | fp32 | 128 B | 20 | **92.30 B/cyc** (Schedule 1) |
| SEL | fp32 select | 32 el | 8 | **26.01 el/cyc** (cited; climb only) |

## LDS — remat load

Band: strided `tid + i*threads` fp32 loads, checksum sink (registry size
cell). One warp issue = 128 B.

| threads | source | rate (B/cyc) |
| --- | --- | ---: |
| 256 (chart) | CF2 validation (archived E=256) 76.35 | 76.35 |
| **256** | registry | **76.38** |
| 512 / 1024 | registry | 95.95 / 97.72 |

Published Expected at chart thread: **76.38 B/cyc**.

## FSETP — kill compare

Registry drained Schedule 2. Published Expected at t256: **25.60 el/cyc**.
(CF1 raised its Expected to a study ceiling of 40.9 after Unroll/packed
exceeded the drained line; CF2 Base remat has not exceeded 25.60 — keep the
registry cite until a climb does.)

| threads | rate (el/cyc) |
| --- | ---: |
| 256 | **25.60** — cited |
| 512 | 32.83 — registry best (cited) |

## STS — predicated kill store

Registry coalesced Schedule 1. Published Expected at t256: **92.30 B/cyc**.

| threads | rate (B/cyc) |
| --- | ---: |
| 256 | **92.30** — cited |
| 1024 | 99.60 — absolute best (cited, not used) |

## SEL — register-keep climbs only

Cited from CF1 / registry Schedule 2 at t256: **26.01 el/cyc**. Used when a
climb if-converts the kill to FSETP+SEL (regkeep).

## Instr / Warp IPC figures

The archived E = 256 chart-thread plots under `plots/`
(`lds-s2-t256.png`, `fsetp-s2-t256.png`, `sts-s1-t256.png` + warp twins)
remain the validation figures. Not re-drawn for E = 2048 — the lines did
not change.
