# SV9 theoretical SIMD

- Shape: `E=256`, `K=8`, arm `keep`, lanes 64. Tile = 256 scores in four
  64-lane strips; work = E×K = 2048 element-rounds. One VF per launch.
- Kept schedule: **S2 (store-hoist)** — VF **569**
  (`runs/try-s2-hoist_store-e256-k8-t64-keep/`, PASS max_abs=0).
  Schedule 1 (the looped baseline, VF 1582) is the climb's starting point.
- Expected rates: registry lines (`cce/techniques/simd-op-bursts.md`: VLDI
  512 B/cyc, VSTI 256 B/cyc) plus the audited cells
  (`simd-uarch/simd-uarch.md`): VMAX/VMIN 7 cyc per folded strip loop,
  VCMAX/VCMIN 17 cyc per fold, VSEL 2.0 cyc/issue (kernel-in-context;
  the burst cell is void).
- Model = `stage-model.md` SIMD form: estimate is
  `ceil(issues / popped per cycle) + latency − 1` per stage; serial bound
  is the terms added.

## 1. Kernel flow

- GM→UB copy of scores (256 fp32 = four 64-lane strips).
- VF: `vld` 4 strips into vector registers; per round k of K:
  `vcmax` per strip → `vmax` fold → `vdupv` broadcast → `vcmp_eq` +
  `vsel` candidates (INT_MAX) → `vcmin` per strip → `vmin` fold →
  `vdupv` → winner; store winner (S1: straight to UB; S2: into
  `wout[k]`, drained after the loop) → `vcmp_eq` + `vsel` kill with NEG.
- UB→GM copy of indices.

## 2. Theoretical estimation (from single-op lines)

**Table 1. Theoretical per-round term (S2 spelling, stages added).**

| Stage | Issues | Rate | Term |
| --- | ---: | --- | ---: |
| `VCMAX` ×4 strips | 4 | 17 cyc/fold, folds overlap | 17 |
| `VMAX` fold chain ×3 | 3 | 7 cyc each, serial on acc | 21 |
| `VDUPS` broadcast | 1 | ~4 cyc | 4 |
| `VCMP_EQ`+`VSEL` cand ×4 | 8 | 2.0 cyc/issue | 16 |
| `VCMIN` ×4 | 4 | 17 cyc/fold | 17 |
| `VMIN` fold chain ×3 | 3 | 7 cyc each | 21 |
| `VDUPS` broadcast | 1 | ~4 cyc | 4 |
| `VCMP_EQ`+`VSEL` kill ×4 | 8 | 2.0 cyc/issue | 16 |
| **Round sum** | | | **116** |
| ×8 rounds | | | **928** |
| Preload `VLD` 1024 B | 4 | 512 B/cyc | 2 |
| Drain 8 stores | 8 | 1 each | 8 |
| **Serial sum (S2 structure)** | | | **~938** |

Measured S2 VF = **569 — 0.61× the serial sum**, so per the consistency
rule the stages overlap: the four per-strip folds of a round and the four
compare/select pairs issue in parallel while the reduce latency drains,
and round k+1's strip folds overlap round k's kill. Round cadence in the
trace: **65 cyc/round** (VCMIN ticks 67/132/197/262/…) with a 39-tick
tail (drain at 397–556). The honest floor is the **round-serial latency
chain**: `vcmax 17 → vmax 21 → vdups 4 → vcmp 7 → vsel 7 → vcmin 17 →
vmin 21 → vdups 4 → vcmp 7 → vsel 7` ≈ 112 cyc/round; the measured 65
shows the hardware already overlaps ~40% of the chain across rounds.

## 3. Case implementation

### Schedule 1 — the looped baseline (discarded)

Spelling: `kloop` macro, `for k in T.serial(8)`; per round the winner is
stored straight to UB (`T.simd.vsts(idx_ub[k], win_b, one)`), kill in
vector registers, the strip vectors `sv[0..3]`/`iv[0..3]` live across
rounds.

```text
SIMD S1, 4 strips of 64 lanes in vector regs, looped:

VR:   sv[0..3] (fp32x64)   <- scores, live across rounds
      iv[0..3] (int32x64)  <- indices, live across rounds
      acc, top_b, gmin, win_b  (per-round temporaries)

per round k (serial loop, loop-carried live set = 8 vector regs):
  VCMAX x4 strips -> VMAX fold -> VDUPS broadcast
  VCMP+VSEL x4    -> VCMIN x4  -> VMIN fold -> VDUPS
  VSTS  winner to UB[k]              <- store INSIDE loop
  VCMP+VSEL x4    kill winner in sv[] <- live set written

what crosses lanes: the two folds per round (vcmax/vmin) and the two
broadcasts (vdups) — everything else is strip-parallel at full VL 64.
```

**Figure 1. S1 Instr IPC, VF window 1582.**

![S1 Instr IPC](../plots/simd-s1-instr.png)

**Table 2. S1 effective rates vs Expected (VF 1582).**

| Instruction | Issues | Busy | Work | Effective | Expected | Case/Theory |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `RV_VLD` (spill reloads) | 180 | 750 | 46080 B | 61.4 B/cyc | 512 B/cyc | **0.12** |
| `RV_VST` (spill stores) | 72 | 282 | 18432 B | 65.4 B/cyc | 256 B/cyc | 0.26 |
| `RV_VLDS` (scalar spill) | 64 | 272 | — | — | — | — |
| `RV_SMEM_BAR` | 114 | 1387 | — | — | — | — |
| `RV_VCMP_EQ` | 64 | 216 | 4096 el | — | 2.0 cyc/issue | 3.4 |
| `RV_VSEL` | 64 | 216 | 4096 el | — | 2.0 cyc/issue | 3.4 |
| `RV_VCMAX` | 8 | 136 | 8 folds | 17.0 cyc/fold | 17 | **1.00** |
| `RV_VCMIN` | 8 | 136 | 8 folds | 17.0 cyc/fold | 17 | **1.00** |
| `RV_VMAX` | 24 | 88 | fold chain | 3.7 cyc/fold | 7 | **1.90** |
| `RV_VMIN` | 24 | 88 | fold chain | 3.7 cyc/fold | 7 | 1.90 |

Justification:

- **The S1 story is register spilling, not the store barrier.** The
  spelling holds 8 live vector registers across the serial loop
  (`sv[0..3]` + `iv[0..3]`); the loop-carried live set exceeds the
  register budget the compiler will give the loop body, so each round
  **spills 8 vectors to UB (`RV_VST` ×8) and reloads ~22 (`RV_VLD`)** —
  round-1 census: VLD 22, VST 8, VLDS 8, SMEM_BAR 14, identical in
  round 2. Only 4 `VLD`s exist in the spelling (init_regs); 176 of the
  180 are spill reloads. The first publication attributed the 1582 to
  the `vsts` store barrier; the store is one `VSTI` per round (16 total)
  and minor — the spills plus their `SMEM_BAR` ordering are the cost.
- **Rates at the line where it matters.** The two cross-lane folds sit
  exactly at 17 cyc/fold (1.00×); the VMAX/VMIN chains run at 1.90× —
  warm folds beat the cold-cell latency, consistent with the S2 finding.
  VCMP/VSEL at 3.4 cyc/issue vs the 2.0 kernel line — the spill traffic
  between pairs spaces them.
- **Weak-spot map:** `RV_VLD` at 0.12× (spill reloads, 750 busy of the
  1582 window) is where S1 loses. The fix is not a faster load — it is
  removing the live set that forces the spills.

### Schedule 2 — store-hoist, straight-line (kept)

Spelling: 8 rounds written out (`round_hoist` macro ×8, constant vector
slots as PTO requires); winners held in `wout[0..7]` vector registers,
one drain after the loop. Same per-round math; the only structural
change is **no loop** and **no store inside the round**.

```text
SIMD S2, 4 strips of 64 lanes, straight-line rounds:

VR:   sv[0..3], iv[0..3]        <- same live set, but the compiler sees
                                   all 8 rounds at once (no loop-carried
                                   ambiguity) -> zero spills
      wout[0..7]                <- winner per round, held to the drain

per round k (straight-line, no back-edge):
  VCMAX x4 -> VMAX fold -> VDUPS -> VCMP+VSEL x4 -> VCMIN x4
  -> VMIN fold -> VDUPS -> wout[k] = winner     <- register, no store
  VCMP+VSEL x4 kill winner in sv[]

after round 7: drain wout[0..7] -> idx_ub (8 scalar VSTI, 397..556)
```

**Figure 2. S2 Instr IPC, VF window 569.**

![S2 Instr IPC](../plots/simd-s2-instr.png)

**Table 3. S2 effective rates vs Expected (VF 569).**

| Instruction | Issues | Busy | Work | Effective | Expected | Case/Theory |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `RV_VLDI` (preload) | 4 | 11 | 1024 B | 93.1 B/cyc | 512 B/cyc | 0.18 |
| `RV_VCMAX` | 8 | 136 | 8 folds | 17.0 cyc/fold | 17 | **1.00** |
| `RV_VCMIN` | 8 | 136 | 8 folds | 17.0 cyc/fold | 17 | **1.00** |
| `RV_VMAX` | 24 | 88 | fold chain | 3.7 cyc/fold | 7 | **1.90** |
| `RV_VMIN` | 32 | 144 | fold chain | 4.5 cyc/fold | 7 | 1.55 |
| `RV_VDUPS` | 16 | 192 | 16 broadcasts | 12.0 cyc | ~4 | 0.33 |
| `RV_VCMP_EQ` | 60 | 120 | — | 2.0 cyc/issue | 2.0 | **1.00** |
| `RV_VSEL` | 60 | 120 | — | 2.0 cyc/issue | 2.0 | **1.00** |
| `RV_VSTI` (drain) | 8 | 50 | 32 B | — | 256 B/cyc | — |

Justification:

- **Issue counts.** VCMAX/VCMIN 8 = 4 strips × 8 rounds; VMAX 24 = 3
  fold-chains × 8 rounds; VMIN 32 = 3 chains × 8 rounds + 1 fold per
  round on the cand scalar (the extra 8); VCMP/VSEL 60 = 8 cand pairs
  ×4 strips (32) + kill pairs (28 — the last round's kill folds into the
  drain, 4 fewer); VLDI 4 = preload; VSTI 8 = drain. All counts start
  rows; no start+completion double count.
- **Rates at or above the line, one below.** Folds 1.00× (17 cyc/fold);
  VMAX/VMIN chains 1.55–1.90× (warm folds, same as S1); VCMP/VSEL exactly
  1.00× (the kernel window is where the 2.0 line was measured). The one
  cell below: `VDUPS` at 0.33× — the broadcast latency (12 cyc busy vs
  ~4 quoted) is a cold single-issue cell number; in the kernel the two
  broadcasts of a round sit on the dependency chain and their latency
  partially hides under the fold drain. Not a schedule loss; a
  conservative-Expected artifact, noted rather than trusted.
- **Coverage.** Focus busy unions sum to 136+136+88+144+192+120+120+50
  = **986 of the 569 window** — heavy overlap (the strip folds and
  compare/select pairs of a round co-issue; round k+1 starts while round
  k's drain completes). The 39-tick tail (556→569 + drain window
  397–556) is the only uncovered stretch.

### The climb (SIMD side)

| Direction | Try | Result |
| --- | --- | --- |
| — (first try) | S2 store-hoist, straight-line | **VF 1582 → 569 (−64%), kept** |

**Conclusion metrics (SIMD):**

| Schedule | VF | el/cyc | Status |
| --- | ---: | ---: | --- |
| S1 looped baseline | 1582 | 1.29 | discarded |
| **S2 store-hoist** | **569** | **3.60** | **kept** |

The climb's weak-spot map pointed at the store/barrier tail; the actual
win came from two coupled changes (straight-line killed the spills, the
hoist killed the in-loop store). Both are part of the kept try; no
separate S1.5 isolation was run.

## 4. Limitations

- **VSEL pure-band line owed** — the burst cell is void; the 2.0
  cyc/issue line is kernel-in-context. A registry row needs a drained
  burst per `simd-op-bursts.md`.
- **VDUPS Expected conservative** — the ~4 cyc quoted is a cold
  single-issue number; the kernel shows 12 cyc busy on the chain. A
  measured in-context broadcast line would sharpen the round chain. The
  audited S2 census names the broadcast row `RV_VDUP` (16 issues, 192
  busy) with a separate `RV_VDUPS` (6 issues, 14 busy) — the table's
  single `VDUPS` row merges the two.
- **Live-set ceiling** — S2's straight-line spelling works at E=256
  because all 8 rounds + 8 winner registers fit the vector register
  budget; a larger E or K re-opens the spill question (S2 at E=512+
  untested here — the E ladder is `ANALYSIS.md` §7).
- **Strip-parallel structure** — 4 strips is the register budget's
  answer at E=256; a different strip count changes every count in
  Table 3.

## 5. Exploration Notes

Ladder text: S1 looped base (1582) → **S2 store-hoist (569, kept)** →
open wall: the 65 cyc/round fold chain.

- **S1 (base, measured)** — the looped spelling spills: 8 vector regs
  live across the loop exceed the budget, so ~22 spill reloads +
  8 spill stores per round. First publication blamed the store barrier;
  the trace census (round-1/round-2 identical spill pattern, VLD 22/8
  per round) corrected this. S1 is the negative record: a loop-carried
  live vector set on this compiler spills.
- **S2 (kept, measured)** — straight-line + hoist: VF 569. Win is the
  sum of zero spills and no in-loop store; the per-round cadence went
  189 → 65 cyc (VCMIN markers).
- **S2 E-ladder (measured, `ANALYSIS.md` §3)** — the live-set ceiling is
  real and bites fast: E=512 (8 strips, 24 VRs) VF 702 with zero spills
  (5.83 el/cyc, the cleanest cell); E=1024 (16 strips) VF 2166 with
  partial spills re-entering (188 `VLDI` reloads, 402 `SMEM_BAR`);
  E=2048 (32 strips) **fails at CCE compile** — `Total stack object size
  21536 > vf stack size 6144`. Generator: `sv9w_s2_e.py`, runs
  `rec-simd-s2-e{512,1024}-k8-t64-keep/`.
- **S2 at K=1 (measured)** — VF 113, 2.27 el/cyc
  (`rec-simd-s2-e256-k1-t64-keep/`); one round, so the drain is 2 `VSTI`
  and the prologue share is visible.
- **Post-S2 directions not run** — kill-pipeline reorder (move the kill
  VCMP+VSEL under round k+1's folds, est. −7×8 = −56) and vdupv-fold
  into compare are open; both are chain cuts on a 569-cycle body whose
  floor the 65 cyc/round cadence already approaches (8 × 65 + 39 = 559).
