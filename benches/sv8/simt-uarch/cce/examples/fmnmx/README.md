# FMNMX single-op Schedules

Hand-written CCE bodies for measuring `SIMT_FMNMX` (fp32 `fmaxf(v, -v)`, the abs idiom). Playbook: `cce/techniques/op-bursts.md`. Ladder: `cce/techniques/single-opcode-burst.md`. Compile/launch: `cce/run/ascend.md`.

## Purity

Preload `LDS` + address adds are the only forced helpers; the sink is a checksum **after** the band. `fmaxf(v, -v)` compiles to `SIMT_FMNMX`; a plain `fmaxf(v, c)` with an immediate compiles to `SIMT_FMNMX_I` (register-source vs immediate-source are different opcodes — count them separately).

## Params

- `-DSIMT_THREADS=128|256|512|1024`
- `-DSIMT_WPT=32` — floats per thread; `N = WPT × threads`

## Schedules

| File | Role | What |
| --- | --- | --- |
| `schedule-1.asc` | step | preload, barrier, abs band, float-sum checksum — band sits under preload drain |
| `schedule-2.asc` | **write** | preload **drained** before the band: separate sink region, load-bearing barrier (thread 0 publishes one value through UB), integer XOR checksum |

```text
Schedule 1 (polluted)            Schedule 2 (drained)
loads ▓▓▓▓▓▓░░░░░░░░             loads ▓▓▓▓▓▓▓▓▓▓  ||
       ░░ abs+loads mixed                        ██████ pure abs
       ░░ → tail gap       checksum ░░░          checksum ░░
```

**Table. elements / busy cycles, fixed 32 el/thread.**

| threads | S1 busy | S1 el/cyc | S2 busy | S2 el/cyc |
| --- | ---: | ---: | ---: | ---: |
| 128 | 381 | 10.75 | 226 | 18.12 |
| 256 | 674 | 12.15 | 439 | 18.66 |
| **512** | **1375** | **11.92** | **859** | **19.07** |
| 1024 | 2627 | 12.47 | 2075 | 15.79 |

S1's busy union is stretched by `SIMT_LDS` / `SIMT_IADD_I` issuing inside the band, plus one 168-cycle all-warp gap at the checksum. S2's band starts after the last preload issue with no gaps. Past 512 the drain no longer pays — 16/32 warps over-fill the window (fall cause: issue-window over-fill, same shape as F2F).

Charts: one IPC + one warps figure at the study's chart thread (512 here); multi-thread numbers live in the table.
