# CF2-theoretical-simd

Staged bound for the CF2 remat + kill-in-shared kernel on the SIMD pipe.
**Focus shape E = 2048, K = 8**, lanes **64** (32 vectors). Estimates use the
pop-and-latency term from `simd-uarch.md`:
`ceil(issues / pops) + latency − 1`. Lines climbed in the archived E = 256
pass; reused for E = 2048 (same flavors). An earlier E = 256 model is in
`../exploration.md`.

## 1. Kernel flow

GM → shared (`s`, `thr_ub`) → SimdVF (remat vload, vbrc, compare+select kill
into shared) → `out_ub` → GM.

| Operator | Opcode | Per issue |
| --- | --- | --- |
| remat / kill load | `RV_VLD` | 256 B (64 el × 4 B) |
| thr broadcast | `RV_VDUPS` | 64 el |
| kill compare | `RV_VCMP_LT` | 64 el |
| kill select | `RV_VSEL` | 64 el |
| kill / publish store | `RV_VST` | 256 B |

Per pass: 32 vector issues per stage (E/64). Scalar `thr[k]` loads once per
pass and broadcasts.

## 2. Theoretical estimation (from single-op)

| Operator | Term | Cycles (I issues) |
| --- | --- | --- |
| RV_VLD / RV_VST | pops 1/cyc, L=10 | ceil(I/1) + 9 |
| RV_VDUPS | 7.0 cyc/issue | 7 × I |
| RV_VCMP_LT / RV_VSEL | pops 1/cyc, L=9 | ceil(I/1) + 8 |

**Base remat** per-pass terms (I = 32):

| Stage | Term | Cycles |
| --- | --- | ---: |
| remat load | 32 + 9 | 41 |
| remat store (scratch) | 32 + 9 | 41 |
| broadcast | 7 × 1 | 7 |
| compare | 32 + 8 | 40 |
| select | 32 + 8 | 40 |
| kill store | 32 + 9 | 41 |

Per pass ≈ 210; ×8 ≈ 1680; publish ≈ 41. **Serial bound ≈ 1721 cyc.**
Overlap bound (longest single chain) ≈ 41.

Measured Base VF: **5132** → **3.0 ×** serial (SMEM_BAR n=265, busy 2682 —
over half the window — plus remat round-trip).

**kill-direct** drops remat store and the scratch load half:

| Stage | Cycles |
| --- | ---: |
| kill load | 41 |
| broadcast | 7 |
| compare | 40 |
| select | 40 |
| kill store | 41 |

Per pass ≈ 169; ×8 ≈ 1352; publish ≈ 41. **Serial bound ≈ 1393 cyc.**

## 3. Case implementation

### Base (remat, lanes 64) — superseded

Run: `runs/simd/remat-e2048-k8-l64/logs/`. VF **5132**.

| Opcode | Issues | Busy | Effective | Expected (band) | Eff/Exp |
| --- | ---: | ---: | ---: | ---: | ---: |
| RV_VLD | 288 | 4975 | 14.8 B/cyc | ~230 | 0.06 |
| RV_VDUPS | 9 | 61 | 9.4 el/cyc | 9.1 | 1.03 |
| RV_VCMP_LT | 256 | 1792 | 9.1 el/cyc | 58.2 | 0.16 |
| RV_VSEL | 256 | 1792 | 9.1 el/cyc | 58.2 | 0.16 |
| RV_VST | 544 | 3675 | 37.9 B/cyc | ~230 | 0.16 |

VST 544 = 256 remat + 256 kill + 32 publish (math without remat: 288).

Instr IPC:

![Base Instr IPC](../plots/base-simd-e2048-l64-instr.png)

### kill-direct — KEPT, new best

Kill straight out of shared `s` — no `scores` scratch (CF1 keep shape on
the vector pipe). VF **580**. Body `climb/cf2v_kill_direct.py`. Run
`runs/simd/killdirect-e2048-k8-l64/logs/`.

| Opcode | Issues | Busy | Effective | Expected (band) | Eff/Exp |
| --- | ---: | ---: | ---: | ---: | ---: |
| RV_VLD | 288 | 489 | 150.7 B/cyc | ~230 | 0.66 |
| RV_VDUPS | 9 | 61 | 9.4 el/cyc | 9.1 | 1.03 |
| RV_VCMP_LT | 256 | 290 | 56.5 el/cyc | 58.2 | 0.97 |
| RV_VSEL | 256 | 290 | 56.5 el/cyc | 58.2 | 0.97 |
| RV_VST | 288 | 371 | 198.7 B/cyc | ~230 | 0.86 |

- VST 544 → **288** (algorithm count); SMEM_BAR 265 → **9**, busy 2682 → 122.
- VF 5132 → **580** (8.8 × shorter). Lands **below** the serial bound
  (580 vs 1393) via compare/select pipe overlap — consistency rule's
  overlapped-schedule case.
- I-cache: no all-warp hole (same as E = 256 kill-direct; max idle ≪ window).

Instr IPC:

![kill-direct Instr IPC](../plots/killdirect-simd-e2048-l64-instr.png)

## 4. Conclusion — performance metrics

| Schedule | VF (cyc) | el/cyc (N=2048) | vs Base |
| --- | ---: | ---: | ---: |
| theory serial (kill-direct work) | 1393 | 1.47 | — |
| Base | 5132 | 0.40 | 1.00 |
| kill-direct (kept) | **580** | **3.53** | **0.11** |

## 5. Limitations

- Base remat round-trip doubles store traffic (544 vs 288) — removed by
  kill-direct.
- Shared round-trip per pass still re-reads `s` every kill (VLD 288); a
  CF1-style RFRES (register-resident SSA chain) would cut that further
  (CF1 RFRES VF 411 at the same shape) — not tried this resize pass; the
  Op-matched kill-direct already wins the published ranking.
- Archived E = 256 kill-direct (VF 326) stays in `../exploration.md`.

## 6. Exploration Notes

- Try 1 kill-direct at E = 2048: KEPT (580 vs Base 5132).
- E = 256 Serial / publish-through-kill not re-run; Base SMEM_BAR tax was
  the dominant gap and kill-direct removed it.
