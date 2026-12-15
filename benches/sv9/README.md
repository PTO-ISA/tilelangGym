# SV9.SkillsTest — file map

ST study of SV9 (TopK e2e, stable min-index-on-ties): TileLang SIMT
(Ascend backend) vs pure TileLang SIMD (PTO backend, `T.simd.*`).
Focus shape E=256 K∈{1,8}; E ladder 512/1024/2048 for head-to-head.
Procedure: `skills-library/analyze/st-analysis/procedure.md`.

## Case kernels (at root)

- `sv9_topk_e2e.py` — SIMT body, `T.SimtVF(threads)`, arm keep/remat.
- `sv9v_topk_e2e.py` — SIMD VMI twin (gate stage only).
- `sv9d_topk_e2e.py` — PTO-DSL twin (gate stage only).
- `sv9w_topk_e2e.py` + `sv9w_gen.py` — pure SIMD spelling, drafted from
  the VMI twin. Pre-climb kept body (VF 1582 @E256K8).
- `sv9w_s2_gen.py` — climb try S2 (store-hoist), **kept**: VF 569.
- `sv9w_s2_e.py` — S2 generator for any (E, K); produced the ladder runs
  `rec-simd-s2-e{256k1,512,1024}` and the E=2048 compile-fail record.
- `run_record_s2_ladder.sh` — npusim record of S2 across the E ladder.
- `verify_twins.py` — numeric gate for SIMT/SIMD vs serial reference.
- `verify_sv9w.py` — numeric gate for the sv9w draft.
- `vf_text.py` — VF window from text dumps (direct camodel runs).

## Study drivers (one per stage)

- `run_gate.sh` + `verify_gate.sh` — gate stage, 3 arms in parallel.
- `run_sweeps.sh` — baseline: SIMT thread sweep + SIMD E ladder (direct
  camodel; text dumps only).
- `run_record.sh`, `rec_simt_ladder.sh` — record kept kernels under
  `npusim record` (instr.bin).
- `run_climb.sh` + `run_one_op.sh` — single-opcode CCE climbs, two lanes.
- `try_s2.sh` + `try_s2.py` — record climb try S2.

## Tools (copies — "run a copy, never the shelf")

- `op-busy-cycles.py` — busy-union per opcode from instr.bin.

## Notes

- `flow-note.md` — ask-first answers + one block per step with status.
- `Analysis.baseline.md` — bodies, focus opcodes, thread sweep, recorded
  bin VF tables, head-to-head.
- `exploration.md` — climb log, final (S2 kept; K-unroll + no-op checks
  discarded; per-try detail in the theoretical files' §5).
- `simt-uarch/simt-uarch.md` — SIMT single-opcode rates (corrected s2
  cells FSETP/IMNMX/SEL + REDUX + matched-launch FMNMX; the withdrawn
  S1 cells' runs were removed, bodies kept as the negative record).
- `simd-uarch/simd-uarch.md` — SIMD rates (VMAX/VMIN/VCMAX/VCMIN/VSEL;
  VLD/VSTI cited).
- `simt-uarch/SV9-theoretical-simt.md`,
  `simd-uarch/SV9-theoretical-simd.md` — theoretical models.
- `ANALYSIS.md` — the study note, spine §1–§7: kept schedules, grids,
  operation breakdown, running IPC, hand-written (PTO-DSL gate trace),
  head-to-head + ratio chart.
- `busy.tsv` — busy-union per climb cell.

## Pre-existing case files (gate-stage registry, not study outputs)

- `VERDICT.md`, `config.toml` — SV9 suite verdict/config.

## runs/

`runs/<kind>-<cell>/logs/` — keep files per recording mode: `npusim
record` runs hold `instr.bin` only (all the recorder writes; the two
text dumps do not exist for these runs); direct camodel runs hold the
two text dumps. Kinds: `gate-`, `verify-`, `sweep-`, `rec-`, `try-`.
Gate cells kept: `gate-{simt,simd}-e256-k{1,8}-t{32,64}-keep`,
`gate-dsl-e256-k8-t32-keep` (the §6 hand-written trace).
`rec-simd-s2-e2048-k8-t64-keep/` holds only `record.log` — the CCE
compile-fail record (stack > VF stack), cited in `ANALYSIS.md` §3.
Lane console logs in `runs/logs/`. Uarch cells: `simt-uarch/runs/`,
`simd-uarch/runs/` (instr.bin only, same reason).
