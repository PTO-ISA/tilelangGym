# SV9 flow note

Ask-first answers (2026-12-09 15:52):

- Backends: SIMT → Ascend TileLang checkout `~/workspace/tilelang` (main@562cbc7c, .venv prebuilt, target `ascend`). SIMD → PTO checkout `~/workspace/simd_exploration/tilelang` (pto-parallel@ebed0aa4, .venv prebuilt, target `pto`). PTOAS: not used. Hand-written arm: the pre-existing PTO-DSL gate twin (`sv9d_topk_e2e.py`, recorded 2026-12-09 at the gate stage, before the ask-first answer was written); no new hand-written body was drafted for this study — the gate trace is reported in `ANALYSIS.md` §6. Both libraries were already built.
- Modes: both. SIMT given (`sv9_topk_e2e.py`, verified max_abs=0). SIMD drafted from the VMI twin into pure TileLang `T.simd.*` (`sv9w`, E=256/K=8/keep, verified max_abs=0) — draft accepted by the numeric check.
- Arm: `keep` only. Shapes: focus E=256 K∈{1,8} T=32; E ladder {512,1024,2048} K=8 for the head-to-head.
- Theoretical model: yes (single-opcode studies + theoretical files). Roof: yes.
- Climb budget: check-ins — report after each schedule try and wait.
- I-cache cuts: ask each time the all-warp 0-IPC hole appears.
- Note dir: `work/ST-Analysis/SV9.SkillsTest/` (this folder). Runs under `runs/`.

## cleanup (user-requested)
status: ok
clock: 6m, 139m
cell: runs/ trimmed to the keep set
run: clean_runs.py (kept: core0.veccore0.{instr_popped,instr}_log.dump + instr.bin per recording mode)
finding: removed npusim/ working areas (per-core dumps, timestamped recorder instances incl. failed duplicates), body/kernel .so+.cpp, *.log, 14 husk dirs; 269M -> 120M. npusim-record runs hold instr.bin only (all the recorder writes); direct-camodel runs hold the two text dumps only.
next: user review of schedules; then S1 decision and ANALYSIS.md

## Registry lookup (single-opcode rates)

SIMT focus opcodes vs `cce/techniques/op-bursts.md`:

| Opcode | Role in SV9 | Registry row? |
| --- | --- | --- |
| `SIMT_FMNMX` (+`_I`) | fp32 max tree | **YES** — 19.07 el/cyc @512t drained (18.12 @128 / 18.66 @256 / 15.79 @1024). Same dtype, same opcode. Cite. |
| `SIMT_FSETP` | score==amax compare | **NO row** — climb |
| `SIMT_SEL` | candidate/kill select | **NO row** — climb |
| `SIMT_IMNMX` / `SIMT_ISETP` | int min-index tree | **NO row** — climb |
| `SIMT_REDUX` | cross-warp reduce | **NO row** — climb |
| `SIMT_LDS` / `SIMT_STS` | working-set traffic | YES — LDS 97.72 B/cyc @1024t fp32 size-scaled; STS 99.60 B/cyc @1024t. Cite. |

SIMD focus opcodes vs `cce/techniques/simd-op-bursts.md`:

| Opcode | Role in SV9 | Registry row? |
| --- | --- | --- |
| `RV_VLD` | working-set load | **YES** — RV_VLDI fp32 512 B/cyc, pops 2, lat 9. (Our kernel emits `RV_VLD`, the row names `RV_VLDI` — near-miss: same op family, guidance only.) |
| `RV_VST` / `RV_VSTI` | idx store | **YES** — VSTI 256 B/cyc. |
| `RV_VMAX` / `RV_VMIN` | max/min trees | **NO row** — climb |
| `RV_VCMAX` / `RV_VCMIN` | cross-lane reduce | **NO row** — climb |
| `RV_VCMP_EQ` / `RV_VSEL` | candidate select | **NO row** — climb |

## Proposed climb (needs your go)

The registry holds the memory ops and `FMNMX`; **8 opcodes have no line**.
Climbing all 8 at full ladder (4 thread cells × Schedules) is a long stage.
My recommendation, ranked by roof impact:

1. **SIMT: `SIMT_SEL` + `SIMT_IMNMX`** — the min-index logic is SV9's
   signature cost; no registry line exists, and the roof table needs one.
2. **SIMT: `SIMT_REDUX`** — one per round; SV8's note flagged REDUX as the
   widest unexplained band. Climb a small ladder.
3. **SIMD: `RV_VMAX` + `RV_VCMAX`** (then `VMIN`/`VCMIN` mirror it) — the
   SIMD max tree; VSEL/VCMP can cite the VMAX line shape if the tree
   structure dominates, or get a short climb.
4. **Skip `SIMT_FSETP`** — its band is narrow (8 issues per K round at t32;
   ~64–512 total) and the compare rides the FMNMX latency anyway; the roof
   can carry it as "no line, latency-bound band".

Cheapest option: climb only items 1–2 (SIMT) and cite SIMD trees from the
VMAX climb; ~3 new CCE bodies × 4 thread cells ≈ 12 recorded runs (~25 min
wall on the two-lane setup).

## baseline
status: ok
clock: 21m, 21m
cell: focus E=256 K=8; best SIMT thread 128 (VF 4098 text)
run: runs/sweep-simt-*, runs/sweep-simd-*/npusim
finding: sweeps all PASS; best SIMT thread 128 (VF 4098; el/cyc 0.50); SIMD E256K8 VF 1582 (2.6x shorter). Kept logs: text dumps only — instr.bin needs the `npusim record` wrap, deferred to the uarch stage.
next: single-opcode rates — registry cited for FMNMX/LDS/STS/VLD/VSTI; 8 opcodes to climb; check-in posted, waiting on climb scope

## single-op correction
status: ok
clock: 40m
cell: {fsetp-s2,imnmx-s2,sel-s2} x {t32,128,256,512,1024} + {fmnmx-s2,redux} t32
run: simt-uarch/runs/*-s2-*, runs/redux-t32
finding: S1 single-op lines were void — stale arithmetic (published rates did not match busy.tsv; 8-16x slip) plus polluted S1 bands (preload drain inside band, no barrier; fsetp-t128 census: 520 IADD + 512 LDS + 512 SEL inside the window). Corrected s2 lines: FSETP 8.13 @t32 / 32.83 @512, IMNMX 9.48 @t32 / 53.72 @512, SEL 7.73 @t32 / 26.01 @256, REDUX 18 cyc/fold @1warp, FMNMX 4.59 @t32. Kernel-at-t32 vs matched-launch lines: FSETP 1.05x, IMNMX 0.42x, SEL 0.59x, REDUX 1.00x — no anomaly. Withdrawn: "select logic 10x more expensive than max reduce".
next: rewrite sv9 uarch §5 row for the correction; SIMD theoretical note (S1/S2 subsections with Instr IPC only)

## simt k-unroll try
status: discarded
clock: 15m
cell: E256 K8 t32, straight-line 8 rounds (T.macro), no loop
run: runs/rec-simt-e256-k8-t32-keep-unroll, plots/simt-unroll-t32-instr.png
finding: VF 1433 vs base 1103 (+30%) — DISCARDED, body returns to base. The branch-tail helpers the try targeted cost only ~8x13=104 ticks of stall plus ~93 helper issues, much of it overlapped; but straight-lining 8 rounds grew the I-stream past the I-cache: a 262-tick all-issue 0-IPC hole at ticks 838-1100 (i-cache-stall.md symptom: global silence inside a repeated body, hole near the end of the long piece). Per-round REDUX gaps went 47/75 alternating -> 45-60 plus one 325. Lesson: at E256 K8 t32 the looped body (1096-tick span) fits I-cache; the 8x-straight-line body does not. The branch stall is the cheaper evil.
next: base stays kept. record try in theoretical note §5; op-matched/serial directions remain no-ops

## simd audit + theoretical note
status: ok
clock: 45m
cell: simd-uarch audit; S1/S2 theoretical note rewrite
run: plots/simd-s1-instr.png, plots/simd-s2-instr.png
finding: VSEL burst cell VOID — window held 192 SMEM_BAR + 74 VSTI store plumbing (steady 11-tick spacing = store cadence, not select pipe) AND the published "64 issues" double-counted start+completion (true: 32). VMAX/VMIN/VCMAX/VCMIN cells clean, stand. NEW S1 story: the looped body spills — 8 live vector regs across the loop exceed budget, ~22 spill reloads (VLD 180 total) + 8 spill stores per round; the first publication's "SMEM_BAR store barrier" attribution was wrong (store is only 1 VSTI/round). S2 cadence 65 cyc/round vs S1 189. Both charts rendered; SIMD note rewritten with per-schedule illustration + rates + chart per stage-model §3.
next: ANALYSIS.md spine §1-§7; SIMD S2 E-ladder 512/1024/2048 for the §7 head-to-head; owed: VSEL pure-burst registry row, negation-free FMNMX t32 cell

## ANALYSIS.md + S2 E-ladder + K=1 cells
status: ok
clock: 40m
cell: S2 E-ladder {512,1024,2048} K8; S2 K1; SIMT K1 t32; PTO-DSL gate trace read; ANALYSIS.md spine §1-§7
run: runs/rec-simd-s2-e{256k1,512,1024,2048}-k8-t64-keep, runs/rec-simt-e256-k1-t32-keep, runs/gate-dsl-e256-k8-t32-keep (trace only), plots/sv9-headtohead-ratio.png
finding: S2 ladder — E512 VF 702 (5.83 el/cyc, ZERO spills, best SIMD cell); E1024 VF 2166 (3.78, spills re-enter: 188 VLDI + 402 BAR); E2048 FAILS AT CCE COMPILE (stack 21536 > vf stack 6144) — S1 carries 3662. S2 K1: VF 113 (2.27 el/cyc) vs SIMT K1 t32 VF 534 (0.48) — K=1 is prologue-dominated on SIMT. PTO-DSL gate trace: VF 521 (228 issues, 8 fewer VMIN than S2) — −8% vs S2 kept. Head-to-head ratios: E256 K1 4.73x, E256 K8 1.94x, E512 2.42x (peak), E1024 1.53x (dip: S2 spills), E2048 1.72x. SIMD leads at every shape. S2 live-set ceiling = strips*3 + K regs; ceiling hits at 16 strips.
next: owed if wanted: VSEL pure-burst registry row; negation-free FMNMX t32 cell; chunked-S2 for E>=1024
