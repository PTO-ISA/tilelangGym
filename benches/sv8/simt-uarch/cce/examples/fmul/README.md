# FMUL single-op Schedules

Hand-written CCE bodies for measuring `SIMT_FMUL` (fp32 multiply, register scale). Playbook: `cce/techniques/op-bursts.md`. Ladder: `cce/techniques/single-opcode-burst.md`. Compile/launch: `cce/run/ascend.md`.

## Purity

Preload `LDS` + address adds are the only forced helpers. The scale must be a **register** (`v[i] * s`): `v * v` compiles to `SIMT_FFMA` (fused square), not `SIMT_FMUL`. Check the trace before publishing — a square masquerading as a multiply is the common mistake.

## Params

- `-DSIMT_THREADS=128|256|512|1024`
- `-DSIMT_WPT=32` — floats per thread; `N = WPT × threads`

## Schedules

| File | Role | What |
| --- | --- | --- |
| `schedule-1.asc` | step | preload, barrier, `v * s` band, store-all sink — band sits under preload drain; at 1024t the busy union fragments (8.28 el/cyc is fragmentation, not the op) |
| `schedule-2.asc` | **write** | preload **drained** before the band: separate sink region, load-bearing barrier, integer XOR checksum |

**Table. elements / busy cycles, fixed 32 el/thread.**

| threads | S1 busy | S1 el/cyc | S2 busy | S2 el/cyc |
| --- | ---: | ---: | ---: | ---: |
| 128 | 164 | 24.98 | 121 | 33.85 |
| 256 | 346 | 23.68 | 203 | 40.35 |
| **512** | **755** | **21.70** | **396** | **41.37** |
| 1024 | 3956 | 8.28 | 1462 | 22.41 |

S2's band starts after the last preload issue with no gaps; S1's band started at tick ~114 with loads still issuing to ~920. The 512 cell sits near the issue limit: 32 elements per issue at 11-cycle active latency ≈ one issue per 2 cycles. Past 512 both schedules fall (issue-window over-fill).

Charts: one IPC + one warps figure at the study's chart thread; multi-thread numbers live in the table.
