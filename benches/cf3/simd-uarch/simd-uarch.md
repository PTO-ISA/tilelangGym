# CF3 SIMD single-opcode rates

Case: CF3 — remat-index kill (`cf3v_remat_idx.py`, `T.SimdVF`, PTO / VMI).
Focus opcodes from `Analysis.baseline.md`: `RV_VLD`, `RV_VCI`, `RV_SADDI`,
`RV_VDUPS`, `RV_VCMP_EQ`, `RV_VSEL`, `RV_VST`. One vector pipe, fp32, VL 64
(256 B register). No thread sweep. Instr IPC only.

Registry (`cce/techniques/simd-op-bursts.md`) holds `RV_VLDI` / `RV_VSTI`,
not the offset forms `RV_VLD` / `RV_VST`, and does not hold `RV_VSEL`.
None of CF3's focus opcodes matches a registry row.

**CF1 help (read-only).** Same CANN, same VL, same VMI surface. CF1 already
climbed `RV_VLD`, `RV_VST`, `RV_VCMP_LT`, and `RV_VSEL` with TileLang VMI
bands (`CF1/simd-uarch/simd-uarch.md`, runs under `CF1/runs/mb-simd/`). Those
numbers are cited here and not re-run. `RV_VCMP_EQ`, `RV_VCI`, and `RV_SADDI`
are CF3-only; they are climbed under `CF3/runs/mb-simd/`. `RV_VDUPS` follows
CF1: no pure band, in-kernel evidence only.

Cycle term: `ceil(issues / popped per cycle) + latency − 1`.

## Case config

| Op | dtype | els / issue | act (cyc) | pops/cyc | source |
| --- | --- | --- | --- | --- | --- |
| RV_VLD | fp32 | 64 (256 B) | 10 | ~2 | cited CF1 |
| RV_VST | fp32 | 64 (256 B) | 10 | ~2 | cited CF1 |
| RV_VCMP_EQ | fp32 predicate | 64 | 7 | 1 (spacing 2) | climbed |
| RV_VSEL | fp32 | 64 | 7 | 1 (spacing 2) | cited CF1 |
| RV_VDUPS | fp32 broadcast | 64 | 7 (in-kernel) | — | cited CF1 |
| RV_VCI | int32 ramp | 64 | 8 | 1 | climbed |
| RV_SADDI | scalar int add | 1 | 3 | 1 | climbed |

## RV_VLD — register-offset vector load (cited CF1)

CF1 `runs/mb-simd/vld-n8`, NVEC=8, TileLang VMI `pto.vmi.vload` → `RV_VLD`.
Not re-run.

```text
UB fp32:  [v0: 64 el][v1: 64 el]…
issue i:  RV_VLD  → vec[i]   (256 B / issue, distinct addresses)
sink:     RV_VST vec[i] → sink[i]
```

| measure | value |
| --- | --- |
| issues | 8 |
| busy union | 17 cyc |
| act | 10 |
| short-burst | 120.5 B/cyc |
| term `ceil(N/2)+10−1` | for N issues |

## RV_VST — register-offset vector store (cited CF1)

CF1 `runs/mb-simd/vst-n8`. Not re-run. Same 2-per-cycle pairing as VLD,
act 10, busy 17 for 8 issues. Term `ceil(N/2)+10−1`.

## RV_VSEL — predicate select (cited CF1)

CF1 `runs/mb-simd/vsel-n8`: compare feeding select, every result live.
8 issues, act 7, busy 14, spacing 2 → 1 pop/cyc. Term `N+6`. Not re-run.

## RV_VCMP_EQ — equality compare (climbed)

CF1 climbed `RV_VCMP_LT` (near-miss). Climbed under `runs/mb-simd/vcmp_eq-n8/`
(`Select(x == b, c, x)`, NVEC=8). Predicate stays live through the select.

```text
band:  RV_VCMP_EQ(x_v, b_v) → mask → RV_VSEL(mask, c, x)
```

| measure | value |
| --- | --- |
| issues | 8 |
| busy union | 22 cyc |
| act | 7 flat |
| spacing | ~2 (same pipe behavior as CF1's VCMP_LT) |
| term `ceil(N/1)+7−1` | **N+6** |

## RV_VCI — lane-index ramp (climbed)

No CF1 row. Band `runs/mb-simd/vci-n8/`: `Select(i == 3, NEG, x[i])` over
NVEC=8. Emits `RV_VCI` + `RV_SADDI` + `RV_VCMP_EQ` + `RV_VSEL` per vector.

```text
issue i:  RV_VCI(base) → lane indices for vector i
```

| measure | value |
| --- | --- |
| issues | 8 |
| busy union | 25 cyc |
| act | 8 flat |
| term | `ceil(N/1)+8−1` = **N+7** |

## RV_SADDI — scalar int add (climbed with VCI)

Same run `runs/mb-simd/vci-n8/`. Forms the index base next to `RV_VCI`.

| measure | value |
| --- | --- |
| issues | 8 |
| busy union | 17 cyc |
| act | 3 flat |
| term | `ceil(N/1)+3−1` = **N+2** |

## RV_VDUPS — scalar broadcast (cited CF1, no pure band)

CF1: standalone `vbrc` segfaults under record; scalar spellings fold away.
Act **7 cyc flat** from in-kernel evidence (CF1 K=8 N=2048: 9 issues). CF3's
own remat kernel shows 9 `RV_VDUPS` at the same act. Capacity row not held.

## Conclusion

| Op | pops/cyc | act | term for N issues | source |
| --- | --- | --- | --- | --- |
| RV_VLD | 2 | 10 | `ceil(N/2)+9` | CF1 |
| RV_VST | 2 | 10 | `ceil(N/2)+9` | CF1 |
| RV_VSEL | 1 (spacing 2) | 7 | `N+6` | CF1 |
| RV_VDUPS | rides compare/select | 7 | in-kernel | CF1 |
| RV_VCMP_EQ | 1 (spacing 2) | 7 | `N+6` | climbed |
| RV_VCI | 1 | 8 | `N+7` | climbed |
| RV_SADDI | 1 | 3 | `N+2` | climbed |
