# SV9 SIMT single-opcode rates

One opcode per launch, hand-written CCE under `simt-uarch/cce/`, recorded
with `npusim record`, decoded from `logs/instr.bin` with `op-busy-cycles.py`.
Busy is the union of the target opcode's per-warp `[issue, completion]`
windows, both ticks included.

**Status after the 2026-12-11 correction:** the S1 bodies below
(`sel.asc`, `imnmx.asc`, `fsetp.asc`) are **discarded** — see §"Correction
record". Every rate in this file is the **Schedule 2** cell
(`{op}-s2.asc`: drained preload, load-bearing barrier, separate sink,
XOR tail — the registry recipe from `cce/techniques/op-bursts.md`). Rate
tables sweep 128 / 256 / 512 / 1024 at 32 elements/thread, plus a
**matched-launch t32 cell** for each op (the SV9 kernel launches at t32;
its theoretical note quotes the t32 column, not the ladder peak).

The registry (`cce/techniques/op-bursts.md`) already holds FMNMX (19.07
el/cyc @512 drained; 18.12 @128) — cited; a t32 FMNMX cell was added for
the matched launch. The ladder covers the SV9 selection-tree opcodes.

## Correction record (2026-12-11)

The first publication of this file quoted FSETP 1.45 / IMNMX 1.23 / SEL
3.50 el/cyc @128. Two independent errors:

1. **Stale arithmetic** — the quoted values did not match the study's own
   `busy.tsv` (FSETP t128: 4096 el ÷ busy 282 = 14.5, published as 1.45 —
   a 10× slip; IMNMX published 16× low, SEL 8× low). The rate column had
   survived from an earlier smaller-WPT run and was never recomputed.
2. **Polluted S1 bands** — the bodies violated the registry's
   drained-preload recipe. Trace census inside the fsetp-t128 window:
   520 `SIMT_IADD_I` + 512 `SIMT_LDS` + 512 `SIMT_SEL` + 256 `SIMT_LOP3`
   alongside the 256 FSETP issues — the "pure compare band" was a
   compare-select-convert composite interleaved with its own preload
   drain, with no barrier to stop the compiler hoisting band issues into
   the drain.

Against those broken lines the SV9 kernel (FSETP 8.53, IMNMX 9.85, SEL
9.14 el/cyc) appeared to run 3–6× "above the line" — physically
impossible, and the tell that the lines, not the kernel, were wrong.
Every rate from the S1 bodies is void; the bodies stay in the tree for
the negative record only.

## SIMT_SEL — candidate / kill select (s2, corrected)

Band: two independent `sel` per element (`a==w ? a : b` twice), RF
residents, drained preload, integer XOR sink. Issues = 2 × elements/32.

| threads | issues | busy | el/cyc (2/el) | run |
| --- | ---: | ---: | ---: | --- |
| 32 | 64 | 265 | 7.73 | `runs/sel-s2-t32/` |
| 128 | 256 | 346 | **23.68** | `runs/sel-s2-t128/` |
| 256 | 512 | 630 | **26.01** | `runs/sel-s2-t256/` |
| 512 | 1024 | 2525 | 12.98 | `runs/sel-s2-t512/` |
| 1024 | 2048 | 5774 | 11.35 | `runs/sel-s2-t1024/` (UB cap 20 el/th) |

Peak ~26 el/cyc @256; over-fill past 256 (the union fragments into
warp-staggered pieces). **Matched-launch line: 7.73 @t32.**

## SIMT_IMNMX — int min tree (s2, corrected)

Band: `min(a[i], w[i])` per element, RF residents, drained preload, XOR
sink.

| threads | issues | busy | el/cyc | run |
| --- | ---: | ---: | ---: | --- |
| 32 | 32 | 108 | 9.48 | `runs/imnmx-s2-t32/` |
| 128 | 128 | 114 | **35.93** | `runs/imnmx-s2-t128/` |
| 256 | 256 | 166 | 49.35 | `runs/imnmx-s2-t256/` |
| 512 | 512 | 305 | **53.72** | `runs/imnmx-s2-t512/` |
| 1024 | 1024 | 2683 | 12.21 | `runs/imnmx-s2-t1024/` (UB cap) |

Rises to 512 (more warps hide the 8-cycle latency) then falls off the UB
cap. **Matched-launch line: 9.48 @t32.**

## SIMT_REDUX — cross-warp reduce

Band: `fmaxf` chain + `asc_reduce_max` tree, one issue per warp. No
preload in band; shape unchanged from first publication (its busy is one
issue per warp, not a stretched union).

| threads | issues | busy | run |
| --- | ---: | ---: | --- |
| 32 | 1 | 18 | `runs/redux-t32/` |
| 128 | 4 | 25 | `runs/redux-t128/` |
| 256 | 8 | 28 | `runs/redux-t256/` |
| 512 | 16 | 64 | `runs/redux-t512/` |
| 1024 | 32 | 209 | `runs/redux-t1024/` |

**Single-warp fold = 18 cycles** (measured at the SV9 launch config) —
the registry's ~7 cyc/fold is a multi-warp co-issue number and must not
be quoted for a 1-warp body. In SV9 (T threads → T/32 REDUX issues per
round × 2 trees) this is a per-round constant: ~25–30 cycles for ≤8
warps.

## SIMT_FSETP — fp32 compare (s2, corrected)

Band: `(a[i]==w[i]) ? a[i] : w[i]` per element — the compare feeds a
select so it must issue; the SEL dual-issues on the int pipe and does
not stretch the FSETP union. RF residents, drained preload, XOR tail.

| threads | issues | busy | el/cyc | run |
| --- | ---: | ---: | ---: | --- |
| 32 | 32 | 126 | 8.13 | `runs/fsetp-s2-t32/` |
| 128 | 128 | 180 | 22.76 | `runs/fsetp-s2-t128/` |
| 256 | 256 | 320 | 25.60 | `runs/fsetp-s2-t256/` |
| 512 | 512 | 499 | **32.83** | `runs/fsetp-s2-t512/` |
| 1024 | 1024 | 2571 | 12.75 | `runs/fsetp-s2-t1024/` (UB cap) |

**Matched-launch line: 8.13 @t32.**

## SIMT_FMNMX t32 cell (registry shape, matched launch)

Registry FMNMX schedule-2 body (`cce/examples/fmnmx/schedule-2.asc`) run
at t32: 32 issues, busy 223 → **4.59 el/cyc** (`runs/fmnmx-s2-t32/`).
The registry ladder line (18.12 @128 → 19.07 @512) is unchanged.

## Takeaway for the SV9 roof

- The corrected ladder says the selection tree is **cheap** at
  throughput (SEL 26, IMNMX 54, FSETP 33 el/cyc at peak cells) — the
  first publication's "select logic is ~10× more expensive than the max
  reduce" conclusion was an artifact of broken lines and is withdrawn.
- What binds the SV9 SIMT kernel is not opcode throughput but the
  **round-serial REDUX chain** (18 cyc/fold at 1 warp) and issue spacing
  under the dependency — see `SV9-theoretical-simt.md` §3.
- Any future study quoting these lines for a kernel must use the
  **matched-launch column** (t32 for a t32 launch), not the ladder peak.
