# SV9 ANALYSIS — TopK e2e, stable min-index-on-ties (keep arm)

Study files: `Analysis.baseline.md` (bodies, thread sweep, first grid);
`simt-uarch/SV9-theoretical-simt.md` (SIMT single-op lines, expected rates,
climb); `simd-uarch/SV9-theoretical-simd.md` (SIMD lines, S1→S2 climb).
Toolchain: SIMT — Ascend backend (`~/workspace/tilelang` main@562cbc7c);
SIMD — PTO backend (`~/workspace/simd_exploration/tilelang`
pto-parallel@ebed0aa4); CANN `cann_92b2`, camodel `Ascend950PR_9599`.

## 1. Test-case design

- Formula (no shelf match; serial top-K): `A[E]` fp32 scores in,
  `IdxOut[K]` int32 out. Per round k: `m = max(A)`;
  `w = min{ i : A[i] = m }`; `IdxOut[k] = w`; `A[w] = NEG`. Ties take the
  smaller index.
- One element = one score of `A`. VF = the `VF_SIMT` (SIMT) or `VF`
  (SIMD) window, `completion − start + 1`. Rate = `E×K / VF` el/cyc.
- Case set: focus shape `E=256, K∈{1,8}`; E ladder `512/1024/2048` (K=8)
  for the growth check; SIMT thread sweep 128/256/512/1024 plus the
  pinned t32 launch config; SIMD lanes 64, no thread sweep.
- Best SIMT thread: **t32** (`Analysis.baseline.md` Table B1b — the whole
  256-score tile fits one warp's fragment RF; every swept thread 128+ is
  slower). Kept schedules: SIMT **Base t32** (VF 1103); SIMD **S2
  store-hoist** (VF 569).

## 2. Layout and schedule

### SIMT — Base t32 (kept)

- One warp owns the tile: 8 fp32 scores + 8 int32 indices per thread in
  fragment RF; indices are lane-derived (regenerated, never reloaded).
- Per round: FMNMX tree → REDUX fold → FSETP → SEL (cand) → IMNMX tree →
  REDUX fold → STS winner → SEL (kill in RF). The round is serial on the
  REDUX completion; nothing crosses warps (there is one warp).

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

- Tile-not-fit: E=2048 at t32 spills to UB (VF 30756, Table B1b); t128
  carries that shape (VF 6286). E=1024 is the spill-free t32 ceiling.

### SIMT — K-unroll (discarded, measured)

- Straight-line 8 rounds to remove the branch tail (`sv9_unroll_gen.py`):
  VF 1433 (+30%) — I-cache 0-IPC hole at ticks 838–1100
  (`i-cache-stall.md`). Documented in the SIMT theoretical file §5; not a
  kept schedule.

### SIMD — S1 looped base (discarded)

- Four 64-lane strips held in vector registers across a `T.serial(8)`
  loop; winner stored to UB inside the round.
- The loop-carried live set (8 vector regs) exceeds the compiler's loop
  register budget → 8 spill stores + ~22 spill reloads per round
  (180 `RV_VLD` total). VF 1582. Sketch and rates: SIMD theoretical file
  §3 Table 2.

### SIMD — S2 store-hoist, straight-line (kept)

- Same math; rounds written out ×8 (constant vector slots as PTO
  requires), winners held in `wout[0..7]` vector registers, one drain
  after the rounds. Zero spills at E=256; round cadence 189 → 65 cyc.

```text
SIMD S2, 4 strips of 64 lanes, straight-line rounds:
VR:   sv[0..3], iv[0..3]        <- live set, compiler sees all 8 rounds
      wout[0..7]                <- winner per round, held to the drain

per round k (straight-line, no back-edge):
  VCMAX x4 -> VMAX fold -> VDUPS -> VCMP+VSEL x4 -> VCMIN x4
  -> VMIN fold -> VDUPS -> wout[k] = winner     <- register, no store
  VCMP+VSEL x4 kill winner in sv[]
after round 7: drain wout[0..7] -> idx_ub (8 scalar VSTI)
```

- Tile-not-fit: the straight-line live set grows with strips —
  8 strips (E=512) still spill-free; 16 strips (E=1024) spills partially;
  32 strips (E=2048) exceeds the VF stack at CCE compile time
  (`Total stack object size 21536 > vf stack size 6144`, clang exit 70).
  The E=2048 SIMD cell is carried by the S1 spelling (VF 3662).

## 3. SIMD performance

**Table S1. SIMD grid, kept schedule per cell (K=8 rows are the E-ladder
sweep; K=1 is the degenerate single-round check).**

| E | K | Schedule | VF | el/cyc | Run |
| ---: | ---: | --- | ---: | ---: | --- |
| 256 | 1 | S2 | 113 | 2.27 | `runs/rec-simd-s2-e256-k1-t64-keep/` |
| 256 | 8 | S2 | 569 | 3.60 | `runs/try-s2-hoist_store-e256-k8-t64-keep/` |
| 512 | 8 | S2 | 702 | 5.83 | `runs/rec-simd-s2-e512-k8-t64-keep/` |
| 1024 | 8 | S2 (partial spills) | 2166 | 3.78 | `runs/rec-simd-s2-e1024-k8-t64-keep/` |
| 2048 | 8 | S1 (S2 > VF stack) | 3662 | 4.47 | `runs/rec-simd-e2048-k8-t64-keep/` |

**Table S2. SIMD E-ladder, S1 looped spelling (reference for the climb;
same cells as Table S1 where both were run).**

| E | K | VF | el/cyc | Run |
| ---: | ---: | ---: | ---: | --- |
| 256 | 1 | 210 | 1.22 | `runs/rec-simd-e256-k1-t64-keep/` |
| 256 | 8 | 1582 | 1.29 | `runs/rec-simd-e256-k8-t64-keep/` |
| 512 | 8 | 1846 | 2.22 | `runs/rec-simd-e512-k8-t64-keep/` |
| 1024 | 8 | 2374 | 3.45 | `runs/rec-simd-e1024-k8-t64-keep/` |
| 2048 | 8 | 3662 | 4.47 | `runs/rec-simd-e2048-k8-t64-keep/` |

- S2 wins every cell it compiles in: −64% at E=256, −62% at E=512, −9% at
  E=1024 (spills re-enter as strips grow: 188 `RV_VLDI` reloads + 402
  `RV_SMEM_BAR` in the E=1024 S2 window vs zero at E=256/512).
- E=512 is S2's best cell: 24 vector registers live, zero spills, 5.83
  el/cyc — the widest the straight-line spelling runs clean.
- Per-opcode breakdown of the kept E=256 cell: SIMD theoretical file §3
  Table 3 (folds 1.00×, VCMP/VSEL 1.00×, broadcast row = `RV_VDUP`
  16 issues / 192 busy — the file's row name `VDUPS` was corrected).

## 4. SIMT performance

- Kept schedule: **Base t32** (section 2). Thread sweep not repeated
  here; see `Analysis.baseline.md` Tables B1/B1b.

**Table T1. SIMT grid, kept launch config per cell (K=8 rows are the
E-ladder sweep; K=1 the single-round check).**

| E | K | threads | VF | el/cyc | Run |
| ---: | ---: | ---: | ---: | ---: | --- |
| 256 | 1 | 32 | 534 | 0.48 | `runs/rec-simt-e256-k1-t32-keep/` |
| 256 | 8 | 32 | 1103 | 1.86 | `runs/rec-simt-e256-k8-t32-keep/` |
| 512 | 8 | 32 | 1696 | 2.42 | `runs/rec-simt-e512-k8-t32-keep/` |
| 1024 | 8 | 32 | 3313 | 2.47 | `runs/rec-simt-e1024-k8-t32-keep/` |
| 2048 | 8 | 32 | 30756 | 0.53 | `runs/rec-simt-e2048-k8-t32-keep/` (spills) |
| 2048 | 8 | 128 | 6286 | 2.61 | `runs/rec-simt-e2048-k8-t128-keep/` |

- el/cyc climbs 1.86 → 2.47 through E=1024 (same RF-resident structure,
  more el per round) and collapses at E=2048/t32 (RF ceiling); t128
  carries that cell at 2.61.

**Table T2. Operation breakdown — Base t32, E=256 K=8, VF 1103
(busy = union of paired start/completion windows; work = 2048 el-rounds).**

| Instruction | Issues | Busy | Work | Effective | Expected (t32) | Case/Line |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `SIMT_LDS` | 4 | 45 | 1024 B | 22.76 B/cyc | 22.76 B/cyc | 1.00 |
| `SIMT_FMNMX` (+`_I`) | 64 | 176 | 2048 el | 11.64 el/cyc | 4.59 el/cyc | 2.53† |
| `SIMT_FSETP` | 64 | 240 | 2048 el | 8.53 el/cyc | 8.13 el/cyc | 1.05 |
| `SIMT_SEL` | 128 | 448 | 2048 el | 4.57 el/cyc | 7.73 el/cyc | 0.59 |
| `SIMT_IMNMX` (+`ISETP`,`IADD_I`) | 133 | 518 | 2048 el | 3.95 el/cyc | 9.48 el/cyc | 0.42 |
| `SIMT_REDUX` | 16 | 288 | 16 folds | 18.0 cyc/fold | 18 cyc/fold | 1.00 |
| `SIMT_STS` | 8 | 168 | 32 B | — (lane store) | — | — |

† Spelling mismatch, not a beat: the t32 FMNMX line was measured on a
`fmaxf(v, −v)` band (one negation `FMNMX_I` per element); the kernel's
tree issues a pure register max. A negation-free t32 cell is owed before
this ratio is read as real (`simt-uarch/SV9-theoretical-simt.md` Table 3
footnote).

**Table T3. Roof — case rate vs line at t32 (same cells as Table T2).**

| Instruction | Case rate | Line (t32) | Case/Line | Bound? |
| --- | ---: | ---: | ---: | --- |
| `SIMT_LDS` | 22.76 B/cyc | 22.76 | 1.00 | preload band only |
| `SIMT_FMNMX` | 11.64 el/cyc | 4.59 (mismatched band) | 2.53† | no |
| `SIMT_FSETP` | 8.53 el/cyc | 8.13 | 1.05 | rides between folds |
| `SIMT_SEL` | 4.57 el/cyc | 7.73 | 0.59 | spaced by REDUX chain |
| `SIMT_IMNMX` | 3.95 el/cyc | 9.48 | 0.42 | spaced by REDUX chain |
| `SIMT_REDUX` | 18 cyc/fold | 18 cyc/fold | 1.00 | **slowest pipe: 16×18 = 288 busy on the serial chain** |

- Justification (full issue-count arithmetic, coverage and the one
  above-line cell): `simt-uarch/SV9-theoretical-simt.md` §3 Table 3.
  Summary: every focus count matches `work ÷ 32 el/issue` exactly; the
  unions overlap heavily (1883 busy vs the 1103 window); the round-serial
  REDUX chain (8 × 18 = 144 busy ticks minimum, serialized by the round
  dependency) is the schedule's bound, not any throughput line.
- Weak spot: IMNMX/SEL sit at 0.42–0.59× their pure-band lines because
  their issues wait on the REDUX completion each round — the schedule
  loses there, not the instructions.

## 5. Running IPC

**Table I1. Issue rates, kept schedules, focus shape E=256 K=8 (every
instruction issued in the VF window, start rows only).**

| Mode | Schedule | VF | Issues | Issue rate |
| --- | --- | ---: | ---: | ---: |
| SIMT | Base t32 | 1103 | 478 | 0.433 /cyc |
| SIMD | S2 store-hoist | 569 | 239 | 0.420 /cyc |

- Same shape, near-same issue rate — SIMD's win is not more issues
  issued per cycle, it is **fewer issues for the same work** (239 vs 478)
  finished in a 569-tick window.

**Figure I1. SIMT Base t32 Instr IPC (VF 1103).** Ticks 0–106 are the
prologue (index setup + 4-issue `LDS` preload band, first compute at
112); the round cadence is the periodic IPC comb.

![SIMT Base t32 Instr IPC](plots/simt-keep-t32-instr.png)

**Figure I2. SIMD S2 Instr IPC (VF 569), same input shape as Figure I1.**
Straight-line rounds, no loop back-edge; the 39-tick drain tail sits at
397–556.

![SIMD S2 Instr IPC](plots/simd-s2-instr.png)

- Pipes: `RVEC*` modules only, no `--omit` for either figure; bins of 20
  (`visualization/instr-ipc.md`). Warp IPC for the SIMT body:
  `plots/simt-keep-t32-warp.png` (1 warp).

## 6. Hand-written

The study's hand-written arm is the **PTO-DSL twin** (`sv9d_topk_e2e.py`,
gate stage, `runs/gate-dsl-e256-k8-t32-keep/`, trace 2026-12-09). No
hand-written CCE body was drafted for this case.

**Table H1. PTO-DSL vs kept SIMD S2, E=256 K=8.**

| Body | VF | el/cyc | Issues | Issue rate |
| --- | ---: | ---: | ---: | ---: |
| PTO-DSL (gate trace) | **521** | 3.93 | 228 | 0.438 /cyc |
| SIMD S2 (kept) | 569 | 3.60 | 239 | 0.420 /cyc |

- The DSL body issues the same focus mix with **8 fewer `VMIN`** (24 vs
  32 — it folds the per-round candidate minimum without the extra fold
  our S2 spelling spends) and lands VF 521, −8% vs S2.
- Gate-stage trace: verified PASS at the gate; not part of the SIMD climb
  (the climb's kept body is the pure-`T.simd.*` S2 spelling).

## 7. Head-to-head

**Table H2. SIMT vs SIMD, kept schedule per cell, bin VF.**

| Shape | SIMT kept (VF) | SIMD kept (VF) | Delta (SIMT−SIMD) | Ratio (SIMT/SIMD) |
| --- | ---: | ---: | ---: | ---: |
| E=256, K=1 | 534 (t32) | 113 (S2) | 421 | 4.73× |
| E=256, K=8 | 1103 (t32) | 569 (S2) | 534 | 1.94× |
| E=512, K=8 | 1696 (t32) | 702 (S2) | 994 | 2.42× |
| E=1024, K=8 | 3313 (t32) | 2166 (S2) | 1147 | 1.53× |
| E=2048, K=8 | 6286 (t128) | 3662 (S1) | 2624 | 1.72× |

- Delta = SIMT VF − SIMD VF; ratio = SIMT VF ÷ SIMD VF; above 1.0 the
  SIMD cell finished first.
- SIMD leads at every shape of this case, smallest at the focus shape
  K=8 (1.94×) and largest at K=1 (4.73× — one round, so the SIMT
  prologue + REDUX chain is the whole story while S2 folds once).
- The ratio is not monotone in E: it peaks at E=512 (S2's spill-free
  best cell, 2.42×), dips at E=1024 (S2's own spills re-enter, 1.53×)
  and recovers at E=2048 where S2 cannot compile and S1's looped spills
  still beat the SIMT t128 spill-carrying cell (1.72×).

**Table H3. Instruction census, E=256 K=8, kept schedules (start-row
issues; SIMT per warp — 1 warp here; SIMD all vector issues).**

| Role | SIMT opcode(s) | Issues | SIMD opcode(s) | Issues |
| --- | --- | ---: | --- | ---: |
| scores in (1024 B) | `SIMT_LDS` | 4 | `RV_VLDI` | 4 |
| max tree | `SIMT_FMNMX`(+`_I`) | 64 | `RV_VCMAX`+`RV_VMAX` | 32 |
| amax compare | `SIMT_FSETP` | 64 | `RV_VCMP_EQ` (cand half) | ~32 |
| candidate select | `SIMT_SEL` (half) | ~64 | `RV_VSEL` (cand half) | ~32 |
| min tree (indices) | `SIMT_IMNMX`(+`ISETP`,`IADD_I`) | 133 | `RV_VCMIN`+`RV_VMIN` | 40 |
| broadcast/fold | `SIMT_REDUX` | 16 | `RV_VDUP`(+`VDUPS`) | 22 |
| kill (compare+select) | `SIMT_ISETP`+`SIMT_SEL` (half) | ~128 | `RV_VCMP_EQ`+`RV_VSEL` (kill half) | ~56 |
| indices out (32 B) | `SIMT_STS` | 8 | `RV_VSTI` | 8 |
| plumbing | LEA/MOVI/PLOP3/BRANCH/… | ~62 | PSET/VCI/VADD/SEND/VF | 12 |

- Why the gap: SIMD issues **half the instructions** (239 vs 478) — each
  vector issue owns 64 lanes, so the two per-element trees cost 32–40
  issues instead of 64–133, and the two cross-lane folds per round cost
  ~22 broadcast-class issues instead of 16 REDUX folds that each stall
  the whole warp 18 cycles. The kill half of SIMT's SEL/ISETP work
  (~128 issues) has no SIMD counterpart per element — it rides the same
  60-issue VCMP/VSEL pool.
- SIMT's remaining edge case is register capacity: at E=1024 one warp
  still holds the tile in RF (VF 3313) while SIMD S2 already spills
  (VF 2166) — and at E=2048 SIMT needs t128 (6286) while SIMD S1 carries
  3662 without any per-element spilling.

**Figure H1. SIMT/SIMD VF ratio across E (K=8).**

![SV9 head-to-head ratio](plots/sv9-headtohead-ratio.png)

Suggestions (one per table/figure; the conclusion is yours):

- Table S1: S2's live set is the binding constraint on the SIMD side — a
  chunked or two-pass S2 spelling (drain every 4 rounds) would trade the
  E=1024 spills and the E=2048 compile failure for a few extra VSTI.
- Table T2/T3: the SIMT round chain is REDUX-serial; a top-2-per-round
  variant is the only spelling that breaks that chain without changing
  semantics (rejected here as out of scope).
- Table H2: at K=1 the SIMT cell is prologue-dominated (67 issues, 534
  ticks); a fused-prologue spelling (skip index regeneration when K=1)
  is the SIMT side's cheapest open win.
- Figure H1: if the E=1024–2048 band matters most, the SIMD schedule
  (not the SIMT launch config) is where the next study should climb.
