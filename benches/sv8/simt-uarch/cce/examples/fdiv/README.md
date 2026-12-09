# FDIV single-op Schedules

Hand-written CCE bodies for measuring `SIMT_FDIV_I` (fp32 register-source reciprocal, `1.0f / v`). Playbook: `cce/techniques/op-bursts.md`. Ladder: `cce/techniques/single-opcode-burst.md`. Compile/launch: `cce/run/ascend.md`.

## Purity

Preload `LDS` + address adds are the only forced helpers; the sink is a checksum after the band. A register source emits `SIMT_FDIV_I` (19-cycle active latency); `a / b` of two registers emits a different expansion — count that variant separately.

## Params

- `-DSIMT_THREADS=128|256|512|1024`
- `-DSIMT_WPT=32` — floats per thread; `N = WPT × threads`

## Schedules

| File | Role | What |
| --- | --- | --- |
| `schedule-1.asc` | step | preload, barrier, reciprocal band, float-sum checksum — band sits under preload drain |
| `schedule-2.asc` | **write** | preload **drained** before the band: separate sink region, load-bearing barrier, integer XOR checksum |

**Table. elements / busy cycles, fixed 32 el/thread.**

| threads | S1 busy | S1 el/cyc | S2 busy | S2 el/cyc |
| --- | ---: | ---: | ---: | ---: |
| 128 | 265 | 15.46 | 228 | 17.96 |
| 256 | 500 | 16.38 | 330 | 24.82 |
| **512** | **943** | **17.37** | **593** | **27.63** |
| 1024 | 1804 | 18.16 | 2932 | 11.18 |

S2's band starts after the last preload issue with no gaps; S1 carried `SIMT_LDS` / `SIMT_IADD_I` inside the band. Past 512 the line collapses (issue-window over-fill): the 19-cycle latency needs fewer in-flight warps than 32 provide. The 16-issue short-band case stays latency-bound — `busy ≈ latency + spacing × (issues − 1)` regardless of either line.

Charts: one IPC + one warps figure at the study's chart thread; multi-thread numbers live in the table.
