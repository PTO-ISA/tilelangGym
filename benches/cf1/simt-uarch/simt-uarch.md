# CF1 SIMT single-opcode rates

Case: CF1 — threshold kill with KEEP (SIMT). Focus opcodes: `SIMT_LDS`,
`SIMT_FSETP`, `SIMT_SEL`, `SIMT_STS`. Shared chart thread: **256** — the
best thread at **N = 2048** (VF 648). Rate tables still sweep
128 / 256 / 512 / 1024. Local Instr/Warp IPC figures for LDS/STS are the
t32 climbs (those cells were unmatched); t256+ load/store lines are
registry cites and were not re-plotted.

Lines from `op-bursts.md`. Matching cells cited. LDS.b32 / STS at t32 were
climbed in the archived N = 256 pass; at t256 they match the registry and
are cited. FSETP / SEL cited at every cell.

## Case config

| Op | dtype | width / warp issue | active latency | row source |
| --- | --- | --- | --- | --- |
| LDS | fp32 (LDS.b32) | 128 B (32 lanes × 4 B) | 28 cyc (climbed; registry 27–29) | climb + registry |
| FSETP | fp32 compare | 32 el | 8 cyc (registry) | cited |
| SEL | fp32 select | 32 el | 8 cyc (registry) | cited |
| STS | fp32 | 128 B | 21 cyc (climbed; registry 20) | climb + registry |

## LDS — load from unified buffer (climbed cell t32)

Schedule 1 of the climb, the registry's size-scaled shape
(`cce/examples/lds/schedule-fp32-size.asc`, strided `tid + i*threads`, pure
checksum sink) re-parameterized at the matched launch: `-DSIMT_THREADS=32
-DLDS_N=256` (8 el/thread). Body kept: `mb/lds_b32_t32.asc`; run `mb/lds32/`.

```text
UB fp32:  [e0 … e31][e32 …]
warp issue: lane0→e0 … lane31→e31     ← 32 × 4 B = 128 B
index: tid + i * 32 (strided). 1 warp in flight (launch is t32)
```

| threads | N | issues | busy (cyc) | rate (B/cyc) |
| --- | --- | --- | --- | --- |
| 32 | 256 (WPT 8) | 8 | 49 | 20.90 — climbed (archived chart thread) |
| **256** | 24576 (WPT 96) | 768 | 10105 | **76.38 — registry (chart thread)** |
| 512 | 49152 (WPT 96) | 1536 | 12914 | 95.95 — registry |
| 1024 | 49152 | 1536 | 12610 | 97.72 — registry |

Sensitivity: t32 is one warp, latency-bound. The published kernel is t256
(8 warps) and quotes **76.38**. The t32 climb is kept so that cell stays
measured.

Latency row (climbed): active **28 cyc/issue**, 8/8 issues paired, zero
unpaired, window holds no all-warp gap.

![LDS t32 Instr IPC](plots/lds32-instr)

![LDS t32 Warp IPC](plots/lds32-warp)

## FSETP — fp32 compare (cited + study ceiling)

Registry row `op-bursts.md` "FSETP": drained Schedule 2
(`cce/examples/fsetp/schedule-2.asc`), band `(a == w) ? a : w`, compare
feeding a select so the FSETP must issue.

| threads | rate (el/cyc) |
| --- | --- |
| 32 | 8.13 — cited |
| 128 | 22.76 — cited |
| 256 | 25.60 — cited |
| 512 | 32.83 — registry best (cited) |
| 1024 | 12.75 (UB cap) — cited |

**CF1 study Expected:** **40.9 el/cyc** — case N×K Effective exceeded the cited sweep (Unroll 36.7, packed 40.9). Consistency rule: raise Expected to the case ceiling until the drained ladder is re-climbed past it (`cf1-theoretical-simt.md` §2.3). Not written back to the skills-library registry.

## SEL — fp32 select (cited + study ceiling)

Registry row "SEL": drained Schedule 2 (`cce/examples/sel/schedule-2.asc`),
band two independent selects per element (winner-tree spelling), integer
XOR sink. CF1 issues one SEL per element (`issues = el/32`).

| threads | rate (el/cyc) |
| --- | --- |
| 32 | 7.73 — cited |
| 128 | 23.68 — cited |
| 256 | 26.01 — cited (old registry best) |
| 512 | 12.98 — cited |
| 1024 | 11.35 (UB cap) — cited |

**CF1 study Expected:** **40.4 el/cyc** — same consistency fix as FSETP (max §3 Effective). Ladder re-climb still open.

## STS — store to unified buffer (climbed cell t32)

Schedule 1 of the climb, the registry's coalesced shape
(`cce/examples/sts/schedule-1.asc`) at the matched launch:
`-DSIMT_THREADS=32 -DSIMT_WPT=8`. Body kept: `mb/sts_t32.asc`; run
`mb/sts32/`.

```text
warp issue: lane0→out[tid] … lane31→out[tid+31]   ← 32 × 4 B = 128 B
8 issues in 2 groups of 4; group tail overlaps the next group's head
```

| threads | N | issues | busy (cyc) | rate (B/cyc) |
| --- | --- | --- | --- | --- |
| 32 | 256 (WPT 8) | 8 | 59 | 17.36 — climbed (archived chart thread) |
| **256** | 8192 (WPT 32) | 256 | 2275 | **92.30 — registry (chart thread)** |
| 512 | 16384 | 512 | 3500 | 95.34 — registry |
| 1024 | 16384 | 512 | 3376 | 99.60 — registry |

Sensitivity cause: one warp — the same latency-bound shape as LDS, plus the
measured group tail/head overlap (group 2's issues land inside group 1's
completion windows; act 21 cyc, busy 59 < naive 168).

Latency row (climbed): active **21 cyc/issue** (registry: 20), 8/8 paired.
The climb exposes a launch-retirement blank documented for the whole study:
`SIMT_END` completes at tick 5756, `VF_SIMT` at 6170 — a ~414-tick post-END
blank with no issue in between, present in every single-launch body
(sts32: 231 ticks). Per `op-bursts.md` ("Microbench vs case VF") this blank
sits outside the busy union. The archived N=256 K=1 anomaly (540 vs 332)
was that drain; at N=2048 t256, K=1 and K=8 windows are close (619 vs 648).

![STS t32 Instr IPC](plots/sts32-instr)

![STS t32 Warp IPC](plots/sts32-warp)

## Conclusion

Lines the SIMT theoretical note uses as **Expected** (best thread **256**, N = 2048):

| Op | Expected | kind |
| --- | --- | --- |
| LDS.b32 | 76.38 B/cyc | cited @t256 (t32 climb 20.90 sits in the table) |
| FSETP | **40.9 el/cyc** | study ceiling (cited sweep peak 32.83 @512) |
| SEL | **40.4 el/cyc** | study ceiling (cited sweep peak 26.01 @256) |
| STS | 92.30 B/cyc | cited @t256 (t32 climb 17.36 sits in the table) |

Theoretical VF range in `cf1-theoretical-simt.md`: **[597, 1003]** (dual-issue min … full serial max). Best case Unroll VF **620**.

t256 has 8 warps: LDS/STS quote the bandwidth cells. FSETP/SEL Expected are study ceilings after N×K case Effective exceeded the cited drained lines (§2.3–2.4 of the theoretical note).
