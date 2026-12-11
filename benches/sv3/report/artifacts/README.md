# SV3 report artifacts (measured)

Per-case simt-asc opsim outputs (cann_91b3 / Ascend950PR_9599, 2026-11-30):

- `trace.json` — chrome trace (core0.veccore0)
- `instr_exe.csv` — instruction execution aggregate (opcode, call_count, cycles)
- `SOURCE.txt` — lowered bisheng source (LDS.32 / F2F / FFMA schedule)

Per-case sv3d (SIMD PTO-DSL) opsim outputs (cann_91b3 / Ascend950PR_9599, 2026-12-11,
pto-b10, `vmi018` ptodsl venv):

- `trace.json` — chrome trace (core0.veccore0)
- `instr_exe.csv` — `core0.veccore0_instr_exe.csv` (opcode, pipe, call_count, cycles)
- `SOURCE.txt` — run provenance (sim_dsl.sh command + env)

The sv3v (simd-pto `T.SimdVF`) arm has no artifacts — PTODSL frontend unavailable
(red per VERDICT). Documented in ANALYSIS.md §4/§7 and EXPLORATION_TRACE.md.
