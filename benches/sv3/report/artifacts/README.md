# SV3 report artifacts (measured)

Per-case simt-asc opsim outputs (cann_91b3 / Ascend950PR_9599, 2026-11-30):

- `trace.json` — chrome trace (core0.veccore0)
- `instr_exe.csv` — instruction execution aggregate (opcode, call_count, cycles)
- `SOURCE.txt` — lowered bisheng source (LDS.32 / F2F / FFMA schedule)

The SVM (sv3d) and simd-pto (sv3v) arms have no artifacts here (ptodsl env not wired);
those arms are documented in ANALYSIS.md §4 and EXPLORATION_TRACE.md.
