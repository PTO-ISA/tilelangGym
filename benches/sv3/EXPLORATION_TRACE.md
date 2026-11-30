# EXPLORATION_TRACE — SV3 (GEMV / thin-GEMM partial-sum RF stress)

## Meta

- **ST id:** sv3
- **Aims:** §1 of `ANALYSIS.md` — measure SIMT-Ascend-default el/cyc + IPC + mix of the A-reload-each-K partial-sum schedule, and the SIMD PTO-DSL advantage.
- **Host:** pto-b10 (`edgexpert-59a6`), Ascend950PR_9599 camodel; laptop repo `tilelangGym`.
- **Pins:** SIMT fresh on **cann_91b3 / cann-9.1.0-beta.3** (`scripts/oneshot/oneshot_sv3.sh` env). SIMD carried from pinned Oct-15 rollup (tilelang remat tip `a3012088`, `cann_92b2`).
- **When:** 2026-11-30.

## Aims lock

GEMV / thin-GEMM: `Acc[M,VL] += A[k,M,VL]·x[k]` (broadcast) for k in 0..K-1, then `Out = Acc`. Two arms: `keep` (Acc live in fragment RF across K) and `split_cm16` (chunk M=16, flush once per chunk). M∈{24,32}, VL=64, K=16, T=32. **Not** an absmax / Case-3 reduce — the SV567 absmax Motif-seed ladder does **not** apply here; the relevant motif ladder is the frontend × arm matrix below.

## Motif seed (SV3-specific — the absmax seed is N/A)

| seed (name) | class | status |
|-------------|-------|--------|
| `simt_asc_keep_m24` | SIMT Ascend default, keep | **✓ measured** el/cyc 0.2283 |
| `simt_asc_keep_m32` | SIMT Ascend default, keep | **✓ measured** el/cyc 0.2355 (SoT) |
| `simt_asc_split_cm16_m32` | SIMT Ascend default, split | **✓ measured** el/cyc 0.2208 |
| `simd_dsl_keep_m24` / `simd_dsl_split_m32` | SIMD PTO-DSL (sv3d) | **✗ absent (env)** — carried from Oct-15 pin (wall/VF ratio) |
| `simd_pto_sv3v` | SIMD via `T.SimdVF` → PTO | **✗ red** — PTODSL frontend unavailable (`No module named 'ptodsl'`); VERDICT 0/61 |
| `softlib_simt` | SIMT SoftLib hand-craft | **deferred** per VERDICT |

## Decision log

1. **simt-asc fresh re-measure** (3 gate cases) — done, gold PASS, this is the primary SIMT arm.
2. **sv3d fresh re-measure** — attempted; blocked: `ptodsl`/`ptoas.mlir` not importable for this user on pto-b10 (`ModuleNotFoundError: No module named 'ptoas.mlir'`). Use pinned Oct-15 wall/VF ratio; **do not invent** DSL el/cyc.
3. **sv3v (simd-pto)** — confirmed red from prior `simd_exploration_sv` log (`PTODSL compiler frontend is unavailable`), same ptodsl root cause.
4. **softlib_simt** — deferred per VERDICT (no simt-pto SoftLib for SV3).
5. PR9 overlays generated for the 3 fresh SIMT cases (opcode_lanes_ipc, all_isa_groups, coverage 1.0).

## Tried / skipped

| item | result |
|------|--------|
| simt-asc m24 keep | PASS, VF 6729, el/cyc 0.2283 |
| simt-asc m32 keep | PASS, VF 8696, el/cyc 0.2355 |
| simt-asc m32 split_cm16 | PASS, VF 9277, el/cyc 0.2208 |
| sv3d fresh (keep/split) | **skipped — env** (ptodsl frontend not wired for this user) |
| sv3v (simd-pto) | **red** (PTODSL frontend unavailable) — matches VERDICT 0/61 |
| softlib_simt | **deferred** (out of SV3 scope) |

## Best-sweep

- **SIMT Ascend default:** SoT = `simt_asc_keep_m32` el/cyc **0.2355** (VF 8696, mid-med IPC 0.30). `keep` beats `split` (−6 % for split) → keep is the SIMT SoT.
- **SIMD:** carried from Oct-15 pin (wall 2.16× / VF 11.1× over simt at m24; 1.13× / 1.61× at m32 split). Fresh **OPEN** (env blocker).
- **PARTIAL** overall — SIMD arm not re-measured in-env; explicit stop reason **No path** (ptodsl frontend unavailable) for sv3v, and **env** for sv3d.

## SEMANTICS_GATE

- simt-asc keep/split: **PASS** — gold `Acc[M,VL] += A·x` exact (`maxabs=0.0`); M·VL elements; not a reduce/gold-G program, so S1/S2/S3 (gold-G / reduce_axis) are **N/A by design**; S4 log↔compute consistent (VF_cyc scales with M and with split overhead, not flat).
- sv3d: **INCONCLUSIVE** — historical wall/VF ratio carried, fresh VF_cyc absent; no era/reduce_axis confusion (GEMV, not Case-3).
- sv3v: **wrong-arm/red** — TileLang→PTODSL frontend unavailable.

## Coverage COMPARE

- SIMT ladder: `keep` (m24 + m32) ✓, `split_cm16` ✓.
- SIMD: `sv3d` ✗ (env), `sv3v` ✗ (red) — both honestly absent, not silently dropped.
- SoftLib SIMT: deferred (not claimed).
- KPI COMPARE: **N/A on clean** (no prior committed SV3 ANALYSIS to diff); Coverage COMPARE is the tag-name table above.

## What-if next

1. Wire the ptoas-vmi `cce-st` / ptodsl venv (`PTOAS_ROOT` + `MLIR_PYTHON_ROOT` + `ptoas.mlir` bindings) and re-measure `sv3d_gemv_partial_keep.py` keep + split under `sim_dsl.sh` → fill SIMD el/cyc + PR9 overlay (§4/§7 MISSING).
2. Sensitivity: M=48/64 (VL-res ~32 VL-reg cliff) and K=8/32 to map the LDS-latency vs MAC slope; T=64/128 ladder for the SIMT default (T-sensitivity §5).
3. SoftLib SIMT hand-craft (if un-deferred): a `__simt_vf__` load-ahead (prefetch A[k+1] while FFMA on A[k]) to hide the ~8 cyc LDS load-to-use — the obvious next win for the SIMT arm.