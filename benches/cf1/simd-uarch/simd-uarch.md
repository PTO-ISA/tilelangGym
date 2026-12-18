# CF1 SIMD single-opcode rates

Case: CF1 — threshold kill with KEEP (SIMD twin `cf1v_pred_thresh_keep.py`,
`T.SimdVF` mask select, PTO backend / VMI). Focus opcodes from
`Analysis.baseline.md`: `RV_VLD` (score reload), `RV_VDUPS` (threshold
broadcast), `RV_VCMP_LT` (compare vs threshold), `RV_VSEL` (kill select),
`RV_VST` (store-back). One vector pipe, fp32, VL 64 (256 B register), no
thread sweep, Instr IPC only (Warp IPC refused).

Lines come from the SIMD registry `cce/techniques/simd-op-bursts.md`
(same toolchain as this study). None of the five focus opcodes has a
matching row: the registry holds the immediate load/store forms
(`RV_VLDI` / `RV_VSTI`) and explicitly does not hold `RV_VSEL`
("Selection-tree and fold look-alikes, not held"). All five were climbed
with CCE/PTO bodies kept under `mb/` and runs under `runs/mb-simd/`.

Cycle term (registry): `ceil(issues / popped per cycle) + latency − 1`.

## Case config

| Op | dtype | elements / issue | act (cyc) | pops/cyc (measured) |
| --- | --- | --- | --- | --- |
| RV_VLD | fp32 | 64 (256 B) | 10 | ~2 (pairing below) |
| RV_VST | fp32 | 64 (256 B) | 10 | ~2 |
| RV_VCMP_LT | fp32 predicate | 64 | 7 | 1 (spacing 2) |
| RV_VSEL | fp32 | 64 | 7 | 1 (spacing 2) |
| RV_VDUPS | fp32 broadcast | 64 | 7 (in-kernel) | — (no pure band, below) |

## RV_VLD — register-offset vector load (climbed)

Band: `mb/simd_burst.asc -DOP=0` after rewrite — `vlds_norm` spellings
issued as `RV_VLDI`, not the kernel's `RV_VLD` (offset-form encoding,
`binary[11:8]` distinguishes them), so the kept climb is the TileLang
VMI body `runs/mb-simd/vld-n8` (`run_case.py compile-vmi vld`, lower
`pto.vmi.vload` → `RV_VLD`): NVEC=8 distinct-address loads, each consumed
by a store to the sink region.

```text
UB fp32:  [v0: 64 el][v1: 64 el]…
issue i:  RV_VLD  → vec[i]   (256 B / issue, distinct addresses)
sink:     RV_VST vec[i] → sink[i]   (keeps loads live)
```

Run `vld-n8`: 8/8 issues paired, act 10 cyc, busy 17 (windows overlap),
8 issues / 17 cyc → **2.1 B-issues per cycle**: pop pattern matches the
registry's VLD row shape (2 pops/cyc, latency 9) at the offset form.

| measure | value |
| --- | --- |
| issues | 8 |
| busy union | 17 cyc |
| bytes | 2048 |
| short-burst rate | 120.5 B/cyc |
| capacity line (formula) | 2 pop/cyc → 512 B/cyc — cited shape |
| term `ceil(8/2)+10−1` | **14 cyc** (measured VF window 60 incl. sink+tail) |

![VLD Instr IPC](plots/vld-n8-instr)

## RV_VST — register-offset vector store (climbed)

Band: `runs/mb-simd/vst-n8` (`compile-vmi vst`): one loaded vector stored
to NVEC=8 distinct sink addresses (constant-source stores stay live).

```text
issue i:  RV_VST vec → sink[i]   (256 B / issue, distinct addresses)
```

Run `vst-n8`: 8/8 paired, act 10, busy 17 — same 2-per-cycle pairing as
VLD. The VF window (392) holds a post-band retirement tail, not store
work (same launch-retirement blank as the SIMT note documents).

| measure | value |
| --- | --- |
| issues | 8 |
| busy union | 17 cyc |
| bytes | 2048 |
| short-burst rate | 120.5 B/cyc |
| capacity line | 1 pop/cyc → 256 B/cyc (registry VSTI shape); offset form pairs to ~2 here |
| term | **14 cyc** |

![VST Instr IPC](plots/vst-n8-instr)

## RV_VCMP_LT — predicate compare (climbed)

Band: `runs/mb-simd/vcmp-n8` (`compile-vmi vcmp`): two independent
Select-compare chains per element, `s1 = x<b ? c : x`, `s2 = x<c ? b : c`,
`y = s1 − s2 + b` — the band's issues are compares; predicates stay live
through the selects. NVEC=8 → 16 compare issues (2 chains × 8 vectors).

```text
chain:  vcmp_lt(x_v, b) → mask       vcmp_lt(x_v, c) → mask'
        (each feeds a vsel; selects dual-slot with compares)
```

Run `vcmp-n8`: 16/16 paired, act 7, busy 33, spacing 2 → **1 pop/cyc at
act 7** (the registry's VADD/VMUL rows pop 2/cyc at act 7–8; the compare
pipe pops 1 here — CF1's kernel shows the same 2-cycle spacing between
compare issues).

| measure | value |
| --- | --- |
| issues | 16 |
| busy union | 33 cyc |
| elements | 1024 |
| short-burst rate | 31.03 el/cyc |
| term `ceil(16/1)+7−1` | **22 cyc** |

![VCMP Instr IPC](plots/vcmp-n8-instr)

## RV_VSEL — predicate select (climbed)

The registry refuses a `RV_VSEL` row from a straight-line burst
("dead-code-eliminated to a single issue"); the climb keeps every result
live the way CF1 does — compare feeding select, select feeding store. Band:
`runs/mb-simd/vsel-n8` (`compile-vmi vsel`): preload compares
`vcmp_lt(b, c)` (the arm's forced helper), then NVEC=8 selects
`vsel(p_i, b, x_i)` — one per vector, distinct data.

```text
preload:  p = vcmp_lt(b, c)              (helper, outside the band union)
band:     issue i: RV_VSEL(p, b, x_i) → r_i   (predicates stay live)
sink:     RV_VST r_i
```

Run `vsel-n8`: 8/8 paired, act 7, busy 14, spacing 2 → 1 pop/cyc, same
pipe behavior as the compare. This is the pure, replayable band the
registry asked for; it can seed a row.

| measure | value |
| --- | --- |
| issues | 8 |
| busy union | 14 cyc |
| elements | 512 |
| short-burst rate | 36.57 el/cyc |
| term `ceil(8/1)+7−1` | **14 cyc** (matches measured busy exactly) |

![VSEL Instr IPC](plots/vsel-n8-instr)

## RV_VDUPS — scalar broadcast (in-kernel evidence; no pure band)

No pure band exists on this toolchain today. Every spelling tried is in
the exploration list of `cf1-theoretical-simd.md`: a standalone `vbrc`
segfaults the simulator under record, a scalar-fold spelling folds away,
and the only reliable emitter is CF1's own spelling (scalar load →
`vbrc` → `vcmp`/`vsel`). Per the user's decision the row quotes the
in-kernel evidence:

- CF1 K=8, N=2048: 9 issues, act 7 each
- CF1 K=1, N=2048: 2 issues, act 7 each
  (same flat act as the archived N=256 in-kernel sample)

Act **7 cyc flat**, identical to VCMP/VSEL — the broadcast rides the same
vector pipe at the same latency. A capacity row is **not held**.

## Conclusion

Pop rate and latency each operator contributes to the SIMD theoretical
note (fp32, VL 64):

| Op | pops/cyc | act | term for N issues |
| --- | --- | --- | --- |
| RV_VLD | 2 | 10 | `ceil(N/2) + 9` |
| RV_VST | 2 | 10 | `ceil(N/2) + 9` |
| RV_VCMP_LT | 1 (spacing 2) | 7 | `N + 6` |
| RV_VSEL | 1 (spacing 2) | 7 | `N + 6` |
| RV_VDUPS | rides VCMP/VSEL pipe | 7 | in-kernel only |

CF1's per-K inner loop at **N = 2048** (32 vectors, lanes 64) costs, per k:
`32·(1 vld + 1 vcmp + 1 vsel + 1 vst)` plus one `vdups`, dominated by the
1-pop compare/select pipe (term 262 cyc at 256 issues).

**Plumbing:** KEEP’s `RV_SMEM_BAR` fences shared-stash VLD/VST; `RV_SZEROEXT`
is scalar zero-extend for k address math. **Kept RFRES** carries scores in VRF
across k → **no** `SMEM_BAR` / `SZEROEXT` (VF 411 vs KEEP 624). See
`cf1-theoretical-simd.md` §2.3 / §3.1.
