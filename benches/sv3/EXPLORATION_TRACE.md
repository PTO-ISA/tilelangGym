# EXPLORATION_TRACE — SV3 (GEMV / thin-GEMM partial-sum RF stress)

## Meta

- **ST id:** sv3
- **Aims:** §1 of `ANALYSIS.md` — measure SIMT-Ascend-default el/cyc + IPC + mix of the A-reload-each-K partial-sum schedule, and the SIMD PTO-DSL advantage.
- **Host:** pto-b10 (`edgexpert-59a6`), Ascend950PR_9599 camodel; laptop repo `tilelangGym`.
- **Pins:** SIMT fresh on **cann_91b3 / cann-9.1.0-beta.3** (`scripts/oneshot/oneshot_sv3.sh` env). SIMD **fresh 2026-12-11** on **cann_91b3** + `vmi018` ptodsl venv (`venv-ptoas-vmi-0.1.3`, PTOAS-main ptodsl) — supersedes the Oct-15 pin (tilelang remat tip `a3012088`, `cann_92b2`).
- **When:** SIMT 2026-11-30; SIMD 2026-12-11.

## Aims lock

GEMV / thin-GEMM: `Acc[M,VL] += A[k,M,VL]·x[k]` (broadcast) for k in 0..K-1, then `Out = Acc`. Two arms: `keep` (Acc live in fragment RF across K) and `split_cm16` (chunk M=16, flush once per chunk). M∈{24,32}, VL=64, K=16, T=32. **Not** an absmax / Case-3 reduce — the SV567 absmax Motif-seed ladder does **not** apply here; the relevant motif ladder is the frontend × arm matrix below.

## Motif seed (SV3-specific — the absmax seed is N/A)

| seed (name) | class | status |
|-------------|-------|--------|
| `simt_asc_keep_m24` | SIMT Ascend default, keep | **✓ measured** el/cyc 0.2283 |
| `simt_asc_keep_m32` | SIMT Ascend default, keep | **✓ measured** el/cyc 0.2355 (SoT) |
| `simt_asc_split_cm16_m32` | SIMT Ascend default, split | **✓ measured** el/cyc 0.2208 |
| `simd_dsl_keep_m24` | SIMD PTO-DSL (sv3d), keep | **✓ measured** el/cyc 1.864 (VF 824, wall 3.14us) |
| `simd_dsl_keep_m32` | SIMD PTO-DSL (sv3d), keep | **✓ measured** el/cyc 0.126 (VF 16230, wall 12.29us) — **register cliff** (156 `RV_SMEM_BAR`) |
| `simd_dsl_split_cm16_m32` | SIMD PTO-DSL (sv3d), split | **✓ measured** el/cyc 0.317 (VF 6469, wall 6.88us) — 16 vregs/chunk, no spill |
| `simd_pto_sv3v` | SIMD via `T.SimdVF` → PTO | **✗ red** — PTODSL frontend unavailable (`No module named 'ptodsl'`); VERDICT 0/61 |
| `softlib_simt` | SIMT SoftLib hand-craft | **deferred** per VERDICT |

## Decision log

1. **simt-asc fresh re-measure** (3 gate cases) — done, gold PASS, this is the primary SIMT arm.
2. **sv3d fresh re-measure (3 arms)** — **done 2026-12-11**: ptodsl now importable (`vmi018` camodel deps venv); m24 keep / m32 keep / m32 split all PASS under `sim_dsl.sh` (gold `maxabs=0.0`). Replaces the Oct-15 pin.
3. **sv3v (simd-pto)** — confirmed red from prior `simd_exploration_sv` log (`PTODSL compiler frontend is unavailable`), same ptodsl root cause.
4. **softlib_simt** — deferred per VERDICT (no simt-pto SoftLib for SV3).
5. PR9 overlays regenerated for the 3 fresh SIMD arms (opcode_lanes_ipc, all_isa_groups, coverage ≥0.99) + the 3 SIMT arms (existing).

## Tried / skipped

| item | result |
|------|--------|
| simt-asc m24 keep | PASS, VF 6729, el/cyc 0.2283 |
| simt-asc m32 keep | PASS, VF 8696, el/cyc 0.2355 |
| simt-asc m32 split_cm16 | PASS, VF 9277, el/cyc 0.2208 |
| **sv3d m24 keep** | **PASS, VF 824, el/cyc 1.864, wall 3.14us** |
| **sv3d m32 keep** | **PASS, VF 16230, el/cyc 0.126, wall 12.29us — spill (156 RV_SMEM_BAR)** |
| **sv3d m32 split_cm16** | **PASS, VF 6469, el/cyc 0.317, wall 6.88us** |
| sv3v (simd-pto) | **red** (PTODSL frontend unavailable) — matches VERDICT 0/61 |
| softlib_simt | **deferred** (out of SV3 scope) |

## Best-sweep

- **SIMT Ascend default:** SoT = `simt_asc_keep_m32` el/cyc **0.2355** (VF 8696, mid-med IPC 0.30). `keep` beats `split` (−6 % for split) → keep is the SIMT SoT.
- **SIMD PTO-DSL (fresh):** best = `simd_dsl_keep_m24` el/cyc **1.864** (VF 824, mid-med IPC 1.9, 93% of 2.0 roof). **m32 keep spills** (156 `RV_SMEM_BAR`) → 0.126 (DSL < SIMT); **m32 split_cm16** recovers to 0.317 (1.43× vs SIMT split). The register cliff (M≤~24 vregs for keep) is the SoT lemma.
- **COMPLETE** both-arm (SIMT + SIMD DSL fresh); sv3v red (wrong-arm), SoftLib deferred.

## SEMANTICS_GATE

- simt-asc keep/split: **PASS** — gold `Acc[M,VL] += A·x` exact (`maxabs=0.0`); M·VL elements; not a reduce/gold-G program, so S1/S2/S3 (gold-G / reduce_axis) are **N/A by design**; S4 log↔compute consistent (VF_cyc scales with M and with split overhead, not flat).
- sv3d keep/split: **PASS (fresh 2026-12-11)** — gold `Acc[M,VL] += A·x` exact (`maxabs=0.0`); VF_cyc scales with M (824 → 16230, spill) and with split (16230 → 6469 recovery), not flat — consistent with a real GEMV, no era/reduce_axis confusion.
- sv3v: **wrong-arm/red** — TileLang→PTODSL frontend unavailable.

## Coverage COMPARE

- SIMT ladder: `keep` (m24 + m32) ✓, `split_cm16` ✓.
- SIMD: `sv3d` ✗ (env), `sv3v` ✗ (red) — both honestly absent, not silently dropped.
- SoftLib SIMT: deferred (not claimed).
- KPI COMPARE: **N/A on clean** (no prior committed SV3 ANALYSIS to diff); Coverage COMPARE is the tag-name table above.

## What-if next

1. SoftLib SIMT hand-craft (if un-deferred): a `__simt_vf__` load-ahead (prefetch A[k+1] while FFMA on A[k]) to hide the ~8 cyc LDS load-to-use — the obvious next win for the SIMT arm.
2. SIMD sensitivity: M=48/64 to confirm the RF cliff knee (already visible 24→32), and the split CM sweep (8/16/32) to find the best chunk under the cliff.
3. Cross-arm re-pin: the fresh SIMT (cann_91b3) is much faster than the Oct-15 pin — re-pin the suite table so wall ratios are apples-to-apples.