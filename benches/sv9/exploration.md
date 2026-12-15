# SV9 exploration (climb log, final)

Ladder rule: a try that shortens the kept schedule's full-case window is
kept; one that does not is discarded and recorded here. Kept schedules go
to `ANALYSIS.md`; per-try detail (diagrams, rates, traces) lives in the
exploration sections of the theoretical files.

## Kept

- SIMT: `sv9_topk_e2e.py` Base t32 — VF **1103** @ E=256 K=8
  (`runs/rec-simt-e256-k8-t32-keep/`).
- SIMD: **S2 store-hoist, straight-line** (`sv9w_s2_gen.py`, recorded via
  `try_s2.py`) — VF **569**, from the S1 looped base 1582 (−64%)
  (`runs/try-s2-hoist_store-e256-k8-t64-keep/`).

## Tries

- **S1 (SIMD kill-pipeline reorder)** — planned, never run. Superseded:
  the S2 trace showed the round cost was spill-driven, not store-barrier
  driven, so the reorder targets the wrong term. See
  `simd-uarch/SV9-theoretical-simd.md` §5.
- **S2 (SIMD store-hoist)** — measured, **kept**: 1582 → 569. Zero
  spills + no in-loop store; round cadence 189 → 65 cyc. E-ladder and
  live-set ceiling: `simd-uarch/SV9-theoretical-simd.md` §5,
  `ANALYSIS.md` §3.
- **K-unroll (SIMT straight-line 8 rounds)** — measured, **discarded**:
  1103 → 1433 (+30%); I-cache 0-IPC hole at ticks 838–1100. Source
  `sv9_unroll_gen.py`; chart `plots/simt-unroll-t32-instr.png`; see
  `simt-uarch/SV9-theoretical-simt.md` §5.
- **No-op checks (SIMT)** — serial re-spell and op-matched re-spell are
  no-ops on this body (the base spelling already is the serial spelling;
  the cand-select reads the fold result). See the SIMT theoretical file,
  climb section.

## Open (not run)

- SIMD chunked S2 (drain every 4 rounds) for E≥1024, where the
  straight-line live set spills or exceeds the VF stack.
- VSEL pure-burst registry row (`simd-uarch/simd-uarch.md` cell is void).
- Negation-free FMNMX t32 cell (closes the 2.53† footnote in the SIMT
  theoretical file).
