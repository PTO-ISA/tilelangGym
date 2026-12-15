# SV9 theoretical SIMT

- Shape: `E=256`, `K=8`, arm `keep`. Tile = 256 scores; work = E×K = 2048
  element-rounds. One VF per launch.
- Best thread from `Analysis.baseline.md`: **t32** (bin VF 1103,
  `runs/rec-simt-e256-k8-t32-keep/`; the 128..1024 sweep line 4098–7634 is
  the fragment-pressure sensitivity, not the kept cell).
- Expected rates: **matched-launch t32 cells** re-run for this note
  (`simt-uarch/runs/{fsetp-s2,imnmx-s2,sel-s2,fmnmx-s2,redux}-t32/`,
  Schedule 2 drained-preload bodies) — see the correction note in §2. The
  ladder-rate registry lines (`cce/techniques/op-bursts.md` FMNMX 18.12
  @128; climbed cells in `simt-uarch/simt-uarch.md`) are throughput lines
  at 128+ threads and do not apply to a 1-warp launch.
- Model = `stage-model.md`: serial bound is the terms added; the kernel's
  honest floor is the round-serial latency chain.

## 1. Kernel flow

- GM→UB copy of scores.
- VF (t32: one warp owns all 256 scores — 8 fp32/thread in RF): per round
  k of K: `amax = max(scores)`; `cand = (scores==amax) ? idx : INT_MAX`;
  `best = min(cand)`; store `IdxOut[k]`; kill `scores==best` with NEG.
- UB→GM copy of indices.

**Table 1. Base work per VF (E=256, K=8).**

| Instruction | Dtype | Per warp issue | Work |
| --- | --- | --- | ---: |
| `SIMT_LDS` | fp32 | 128 B | 1024 B (one preload) |
| `SIMT_FMNMX` (+`_I`) | fp32 | 32 el | 2048 el |
| `SIMT_FSETP` | fp32 | 32 el | 2048 el |
| `SIMT_SEL` | — | 32 el | 2048 el |
| `SIMT_IMNMX` / `SIMT_ISETP` | int32 | 32 el | 2048 el |
| `SIMT_REDUX` | — | 1/warp | 16 folds (2 trees × 8 rounds; 1 warp at t32) |
| `SIMT_STS` | int32 | 4 B | 32 B |

## 2. Theoretical estimation (from single-op lines)

**Correction record (2026-12-11).** The first publication of this study
quoted FSETP 1.45 / IMNMX 1.23 / SEL 3.50 el/cyc. Both the numbers and
the bodies were wrong:

1. **Stale arithmetic** — the quoted rates did not match the study's own
   `busy.tsv` (e.g. FSETP t128: 4096 el over busy 282 = 14.5, published
   as 1.45). The table had survived from an earlier smaller-WPT config.
2. **Polluted bands** — the S1 bodies violated the registry's
   drained-preload recipe (`cce/techniques/op-bursts.md`): preload
   interleaved with the band (520 `IADD_I` + 512 `LDS` inside the
   fsetp-t128 window), a convert+select composite fused into the "pure"
   compare band, no load-bearing barrier. The busy unions stretched
   accordingly.

Re-run with Schedule 2 bodies (`{fsetp,imnmx,sel}-s2.asc`, barrier +
separate sink + XOR tail; band purity verified by trace census). The
kernel never beat any line — the lines were simply broken.

**Table 2a. Corrected single-op lines (el/cyc; SEL counts 2 sel/el).**

| Body | t32 | t128 | t256 | t512 | t1024 |
| --- | ---: | ---: | ---: | ---: | ---: |
| `SIMT_FSETP` (s2) | **8.13** | 22.76 | 25.60 | **32.83** | 12.75 |
| `SIMT_IMNMX` (s2) | **9.48** | 35.93 | 49.35 | **53.72** | 12.21 |
| `SIMT_SEL` (s2) | **7.73** | 23.68 | **26.01** | 12.98 | 11.35 |
| `SIMT_FMNMX` (registry s2) | **4.59** | 18.12 | 18.66 | 19.07 | 15.79 |
| `SIMT_REDUX` (1 warp) | **18 cyc/fold** | — | — | — | — |

Shape: throughput rises with warps to ~512 where the window over-fills —
the same curve the registry holds for FMNMX/FDIV/FMUL. The 1024 cells
fall off the same UB-cap cliff as before (fixed-N artifact).

**Table 2b. Theoretical value at the matched launch (t32 Expected).**

| Instruction | Work | Expected (t32) | Term |
| --- | ---: | ---: | ---: |
| `SIMT_LDS` | 1024 B | 22.76 B/cyc * | 45 |
| `SIMT_FMNMX` | 2048 | 4.59 el/cyc | 446 |
| `SIMT_FSETP` | 2048 | 8.13 el/cyc | 252 |
| `SIMT_SEL` | 2048 | 7.73 el/cyc | 265 |
| `SIMT_IMNMX` | 2048 | 9.48 el/cyc | 216 |
| `SIMT_STS` | 32 B | — | 0 |
| `SIMT_REDUX` serial | 16 folds | 18 cyc/fold | 288 |
| **Serial sum** | | | **~1512** |

\* LDS t32 cell: 1024 B over the 4-issue preload busy (45 cyc) = 22.76
B/cyc; the registry's 79.92 B/cyc line is a 1024t size-scaled peak and
does not apply at 1 warp.

The serial sum (~1512) is an upper bound the kernel already beats (1103),
because the model adds stages back to back while the real warp co-issues
the two trees and overlaps bands. The honest floor is the **round-serial
latency chain** (cold per-op latencies at 1 warp): FMNMX 9 + FSETP 8 +
SEL 8 + IMNMX 9 + REDUX 18 ≈ 52–60 cyc/round → **~420–480** total.
Measured 1103 sits ~2.4× above the chain floor: each round serializes on
the REDUX completion (18 cyc at 1 warp, no second warp to hide it
behind), and the compare/min bands between folds fill at ~half their
t32 line.

## 3. Case implementation

### Base — the baseline body at t32 (kept)

Spelling: one `T.SimtVF(threads=32)`; 8 fp32 scores + 8 int32 indices per
thread in fragment RF; K-round loop straight from the dialect (reduce →
compare-select → min reduce → store → kill).

```text
SIMT t32, one warp owns the tile (E=256 -> 8 el/thread in RF):

lane:      l0            l1            ...  l31
RF:        s[0..7]       s[0..7]       ...  s[0..7]      <- scores 8l + l
           i[0..7]=l+32k indices in RF (regenerate, never reload)

per round k (all lanes in lockstep, 1 warp):
  FMNMX  tree over 8 el/lane  -> amax (per-lane running max)
  REDUX  cross-lane fold      -> warp amax
  FSETP  s == amax ?          -> predicate
  SEL    i : INT_MAX          -> cand
  IMNMX  tree over 8 el/lane  -> min cand
  REDUX  cross-lane fold      -> winner (min index on ties)
  STS    IdxOut[k] = winner   (1 lane)
  SEL    NEG : s              -> kill winner in RF
```

**Figure 1. Base Instr IPC, thread 32, VF window 1103.** Ticks 0–106 are
the prologue (index setup + the 4-issue `LDS` preload band, completing at
106; first compute issue `FMNMX` at 112) — real serial work, ~10% of the
window, not a stall artifact.

![Base Instr IPC](../plots/simt-keep-t32-instr.png)

**Figure 2. Base Warp IPC, thread 32 (1 warp — the kept launch is one
warp; the sweep's 128–1024 cells are the fragment-pressure negative
result, not this body).**

![Base Warp IPC](../plots/simt-keep-t32-warp.png)

**Table 3. Base effective rates vs matched-launch Expected (VF 1103).**

| Instruction | Issues | Busy | Work | Effective | Expected (t32) | Case/Theory |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `SIMT_LDS` | 4 | 45 | 1024 B | 22.76 B/cyc | 22.76 | 1.00 |
| `SIMT_FMNMX` (+`_I`) | 64 | 176 | 2048 el | 11.64 el/cyc | 4.59 | **2.53**† |
| `SIMT_FSETP` | 64 | 240 | 2048 el | 8.53 el/cyc | 8.13 | **1.05** |
| `SIMT_SEL` | 128 | 448 | 2048 el | 4.57 el/cyc | 7.73 | **0.59** |
| `SIMT_IMNMX` (+`ISETP`,`IADD_I`) | 133 | 518 | 2048 el | 3.95 el/cyc | 9.48 | **0.42** |
| `SIMT_REDUX` | 16 | 288 | 16 folds | 18.0 cyc/fold | 18 cyc/fold | **1.00** |
| `SIMT_STS` | 8 | 168 | 32 B | — (lane store) | — | — |

† The one cell above its line. The t32 FMNMX Expected (4.59) was measured
on the registry band `fmaxf(v, -v)` — an FMNMX issue **plus a negation
FMNMX_I per element** — so the band's line is ~half what a pure
register-max band sustains. The kernel's tree issues pure register max
(one FMNMX family issue per 32 el) with no negation work, hence 11.64.
The honest matched-spelling line for the kernel's tree is therefore
~2× the quoted 4.59; re-running a negation-free FMNMX cell at t32 is
owed before this ratio is read as a real beat. Unlike the SEL/IMNMX/FSETP
case this is a spelling mismatch (different microband), not a broken
line — the registry shape was measured correctly, it just measures a
different band than the kernel's.

Justification:

- **Issue counts** (busy-union pairing, start rows only; the census double
  counts start+completion). At t32 (1 warp × 32 lanes): FMNMX family
  56 + 8 `_I` = 64 = 2048 el ÷ 32 el/issue exactly; FSETP 64 = 2048/32;
  SEL 128 = two selects per element (cand-select + kill-select) =
  2 × 2048/32; ISETP 64 = the kill's index compare 2048/32; IMNMX 56
  with 13 `IADD_I` folding the first round's tree; LDS 4 = 1024 B ÷
  256 B per warp issue; STS 8 = 8 rounds × 1 lane store; REDUX 16 =
  2 trees × 8 rounds. All counts justified; no spills (`STK` absent).
- **Rates against the line — clean at every cell, one spelling
  mismatch.** The one anomaly (earlier draft: FSETP 5.88×, IMNMX 8.0×
  "above the line") is gone; it was a stale-and-polluted Expected column,
  not kernel magic. The remaining structure is honest:
  - **REDUX 1.00×, 18 cyc/fold at 1 warp** — the fold latency is the
    critical chain; with no second warp to overlap, this term is fixed.
  - **IMNMX 0.42×, SEL 0.59×** — the selection tree does not reach its
    pure-band line because its issues are spaced by the round-serial
    REDUX dependency, not issued back-to-back. This is the weak-spot map
    (`stage-model.md` §2): the schedule loses here, not the instruction.
  - **FSETP 1.05×** — the compares ride dense between folds (they do not
    wait on the fold result), so they reach the line.
  - **FMNMX 2.53× (spelling mismatch, see †)** — the t32 Expected band
    `fmaxf(v,-v)` carries a negation FMNMX_I per element; the kernel's
    tree is a pure register max. The 2.53× reflects the band difference,
    not a beat; a negation-free t32 cell is the owed fix.
- **Coverage.** Sum of focus-opcode busy unions = 45+176+240+448+518+
  288+168 = **1883 cycles against the 1103-cycle window** — the unions
  overlap heavily (the FMNMX tree co-issues inside the SEL band; the
  ISETP/IADD tree overlaps the IMNMX band; REDUX hides under the next
  round's compare band). No all-warp 0-IPC hole in Figures 1–2 (the
  I-cache question from ask-first item 11 does not fire).

### The climb (SIMT side)

Two first directions per `stage-model.md`:

- **Serial** — one band per stage, back to back: the kernel already is
  one band per stage (the dialect lowers the reduce chain as written); a
  fatter single band cannot shorten the round-serial chain. Skipped as a
  no-op try: the base spelling *is* the serial spelling.
- **Op-matched** — write the winning single-op spelling into the kernel:
  the s2 ladders show SEL/IMNMX/FSETP all reach 23–54 el/cyc at 128–512
  threads with back-to-back bands; the kernel cannot take that spelling
  without breaking the round dependency (the cand-select *reads* the
  fold result). Nothing to re-spell. Skipped as a no-op try.

**K-unroll (measured, discarded)** — straight-line 8 rounds to remove the
per-round branch tail: VF 1433 (+30%), an I-cache 0-IPC hole at
ticks 838–1100; see §5.

**Optional directions considered and refused** (see §5): two-warp split
(t64) — the sweep measured it worse (fragment pressure); fold FSETP into
SEL — no fused compare-select in the SIMT ISA.

**Conclusion metrics (SIMT):**

| Schedule | VF | el/cyc | Status |
| --- | ---: | ---: | --- |
| Base t32 | 1103 | 1.86 | **kept** |
| Base t128 (sweep cell) | 4098 | 0.50 | measured, not the launch cell |

No SIMT climb try was kept; the base body is the kept schedule. The
SIMT story of this study is the sweep's negative result (fragment
pressure above t32) plus the t32 chain floor.

## 4. Limitations

- **Throughput lines ≠ matched-launch lines** — the ladder cells peak at
  128–512 threads (FSETP 32.8, IMNMX 53.7, SEL 26.0 el/cyc) and would
  overestimate the t32 kernel by 3–6× if quoted as its Expected. Any
  later study reusing this case must match the launch config to the
  launch it models, or re-run the cell at that launch.
- **Single-warp REDUX latency** — 18 cyc/fold measured at t32; the
  registry's ~7 cyc/fold line is a multi-warp co-issue number. At 1 warp
  the fold has nothing to hide behind.
- **Register ceiling** — the largest spill-free shape at t32 is E=1024
  (32 el/thread); E=2048 spills to UB (VF 30756, `Analysis.baseline.md`
  Table B1b). t128 carries E=2048 at VF 6286.
- **Round-serial chain** — each round ends in a REDUX completion the next
  round's compare reads; no SIMT spelling overlaps it without changing
  the semantics (top-2 per round).

## 5. Exploration Notes

Ladder text: Base t32 → (Serial: no-op) → (Op-matched: no-op) →
**K-unroll: DISCARDED** → refused {t64 split, FSETP fold} → **kept: Base
t32, VF 1103**. Open wall: the 8-round REDUX serialization.

- **K-unroll (discarded, measured)** — straight-line 8 rounds (`T.macro`
  per round, no loop, `sv9_unroll_gen.py`, try aimed at the branch tail:
  8 `BRANCH` + 13 `IADD_I` + 9 `ISETP_I` + per-round `LEA`, whose
  taken-branch stall cost 8 × 13 = 104 ticks in the base trace). Result:
  **VF 1433 vs base 1103 (+30%)**. The I-stream grew past the I-cache —
  a **262-tick all-issue 0-IPC hole at ticks 838–1100** near the end of
  the straight-line body (`i-cache-stall.md` symptom; per-round REDUX
  gaps 47/75 alternating → 45–60 plus one 325). The looped base body
  (1096-tick span) fits I-cache; the 8×-straight-line body does not. The
  branch stall is the cheaper evil. Chart: `plots/simt-unroll-t32-instr.png`.

- **S1 single-op bodies (discarded)** — first publication of the
  SEL/IMNMX/FSETP lines used S1 bodies (no barrier, no separate sink)
  plus a stale arithmetic pass; produced FSETP 1.45 / IMNMX 1.23 / SEL
  3.50 el/cyc and, against them, an impossible kernel at 3–6× the line.
  Bodies kept as `cce/{sel,imnmx,fsetp}.asc` for the negative record;
  all rates from them are void. Corrected cells:
  `simt-uarch/runs/{fsetp-s2,imnmx-s2,sel-s2}-t{32,128,256,512,1024}/`.
- **Thread sweep 128–1024** (measured, `Analysis.baseline.md` Table B1b):
  all cells slower than t32 — 4098/4301/5270/7634. Cause: the fragment
  RF holds 256 scores only when one warp owns the tile; every extra warp
  multiplies REDUX cross-warp traffic and rounds lose the RF residency.
  Not a schedule, a launch-config fact; recorded here because it is the
  SIMT climb's main negative result.
- **Kill-pipeline reorder (refused, not run)** — moving the kill select
  off the per-round critical path would need it to issue after the fold
  completes (the kill reads the winner), so on SIMT the kill is not a
  removable chain step; the round chain is REDUX-bound and the reorder
  has no slack to take.
- **K=1 pinned cell (measured, `ANALYSIS.md` §4)** — Base t32 at
  E=256 K=1: VF 534, 0.48 el/cyc (`rec-simt-e256-k1-t32-keep/`); 67
  issues, so the cell is prologue-dominated (index setup + preload +
  2 folds ≈ the whole compute). Recorded as the head-to-head K=1 row.
