# CF2-theoretical-simt

Staged bound for the CF2 remat + kill-in-shared kernel on the SIMT pipe.
**Focus shape E = 2048, K = 8**; stock cell = best thread **t256**
(`Analysis.baseline.md`). Lines from the SIMT registry
(`cce/techniques/op-bursts.md`), cited in `simt-uarch.md` (same cells as
CF1; not re-run). An earlier E = 256 model is archived in
`../exploration.md`.

## 1. Kernel flow

Data path: GM → shared (`s`, `thr_ub`) → SimtVF region (remat load, compare,
predicated store) → shared `out_ub` → GM.

| Operator | Opcode | Dtype | Per warp issue |
| --- | --- | --- | --- |
| remat load | `SIMT_LDS` | fp32 | 128 B (32 lanes × 4 B) |
| kill compare | `SIMT_FSETP` | fp32 | 32 el |
| kill store (predicated) | `SIMT_STS` | fp32 | 128 B |
| publish copy | `SIMT_LDS`+`SIMT_STS` | fp32 | 128 B / 128 B |

At t256: 8 warps, 8 el/thread. Per pass: 2048 el remat + compare + conditional
store. K=8 passes + one publish sweep.

## 2. Theoretical estimation (from single-op)

Lines at t256 (registry, cited):

| Operator | Line (t256) | Source |
| --- | ---: | --- |
| LDS | 76.38 B/cyc | `op-bursts.md` LDS.b32 size cell |
| FSETP | 25.60 el/cyc | `op-bursts.md` FSETP Schedule 2 |
| STS | 92.30 B/cyc | `op-bursts.md` STS Schedule 1 |
| SEL | 26.01 el/cyc | cited (regkeep only) |

**Base remat** unique-traffic serial terms:

| Operator | Work | Term |
| --- | ---: | ---: |
| LDS | 8×8192 (remat) + 8192 (publish) = 73728 B | 73728 ÷ 76.38 = **965** |
| FSETP | 8×2048 = 16384 el | 16384 ÷ 25.60 = **640** |
| STS | 8×8192 (kill) + 8192 (publish) = 73728 B | 73728 ÷ 92.30 = **799** |
| **serial sum** | | **2404 cyc** |

Measured Base VF at t256: **2946** → **1.23 ×** the serial sum (E = 256 was
2.52 × — occupancy was the gap).

**Regkeep** unique-traffic serial terms (one load, K kills in RF, one store):

| Operator | Work | Term |
| --- | ---: | ---: |
| LDS | 8192 B (scores) + thr | ≈ 8192 ÷ 76.38 = **107** |
| FSETP | 16384 el | **640** |
| SEL | 16384 el | 16384 ÷ 26.01 = **630** |
| STS | 8192 B | **89** |
| **serial sum** | | **≈ 1466 cyc** |
| dual-issue min (FSETP ‖ SEL) | | **≈ 836 cyc** |

## 3. Case implementation

### Base (remat, t256) — superseded by climb

Illustration — 8 el/thread; every pass reloads `s[i]` from shared, compares,
predicated kill-store into `s`; compiler barriers between remat and kill;
final `s → out_ub`.

Run: `runs/simt/remat-e2048-k8-t256/logs/`. VF **2946**.

| Opcode | Work (issued) | Busy | Effective | Expected | Eff/Exp |
| --- | ---: | ---: | ---: | ---: | ---: |
| SIMT_LDS | 352 × 128 B = 45056 B | 1645 | 27.4 B/cyc | 76.38 | 0.36 |
| SIMT_FSETP | 512 × 32 = 16384 el | 925 | 17.7 el/cyc | 25.60 | 0.69 |
| SIMT_STS | 544 × 128 B = 69632 B | 1339 | 52.0 B/cyc | 92.30 | 0.56 |

Instr IPC:

![Base Instr IPC](../plots/base-simt-e2048-t256-instr.png)

### no-sync — KEPT intermediate

`tl.disable_thread_storage_sync`: 64 BAR issues → 0. VF **2097** vs Base
2946. Body `climb/cf2_nosync.py`. Run
`runs/simt/nosync-e2048-k8-t256/logs/`.

| Opcode | Issues | Busy | Effective | Expected | Eff/Exp |
| --- | ---: | ---: | ---: | ---: | ---: |
| SIMT_LDS | 352 | 1966 | 22.9 B/cyc | 76.38 | 0.30 |
| SIMT_FSETP | 512 | 1549 | 10.6 el/cyc | 25.60 | 0.41 |
| SIMT_STS | 544 | 1964 | 35.5 B/cyc | 92.30 | 0.38 |

### regkeep — KEPT, new best

CF1 keep shape: load `s[tid+…]` once, kill in registers (FSETP+SEL), publish
once. VF **648**. Body `climb/cf2_regkeep.py`. Run
`runs/simt/regkeep-e2048-k8-t256/logs/`.

| Opcode | Issues | Busy | Effective | Expected | Eff/Exp |
| --- | ---: | ---: | ---: | ---: | ---: |
| SIMT_LDS | 96 | 282 | 43.6 B/cyc | 76.38 | 0.57 |
| SIMT_FSETP | 512 | 435 | 37.7 el/cyc | 25.60 | 1.47 ⚠ |
| SIMT_SEL | 512 | 429 | 38.2 el/cyc | 26.01 | 1.47 ⚠ |
| SIMT_STS | 32 | 226 | 18.1 B/cyc | 92.30 | 0.20 |

⚠ FSETP/SEL Effective above the drained registry line — same ceiling CF1
hit. Raise study Expected to the case ceiling (**37.7 / 38.2**) for the
consistency rule; do not move the registry row. Regkeep lands **below** the
serial sum (648 vs 1466) via FSETP ‖ SEL dual-issue (dual-issue min ≈ 836;
648 is 0.77 × that floor — memory hides under compares).

Instr IPC:

![regkeep Instr IPC](../plots/regkeep-simt-e2048-t256-instr.png)

### Retire residual

At E = 2048 the block-retire residual after last `SIMT_END` is **16–22
ticks** on every schedule (Base 20, nosync 16, regkeep 22). The E = 256
anomaly (residual 196–252 on short bodies) does **not** repeat — occupancy
at 8 warps retires the block promptly. Dual-metric reporting (gross / net)
is no longer required for the published focus; net ≈ gross − 20.

## 4. Conclusion — performance metrics

| Schedule | VF (cyc) | el/cyc (N=2048) | vs Base |
| --- | ---: | ---: | ---: |
| theory serial (Base work) | 2404 | 0.85 | — |
| Base | 2946 | 0.70 | 1.00 |
| no-sync (kept) | 2097 | 0.98 | 0.71 |
| regkeep (kept) | **648** | **3.16** | **0.22** |

## 5. Limitations

- FSETP/SEL study ceiling above drained registry line (regkeep) — same as
  CF1; Expected raised to case ceiling for Eff/Exp ≤ 1 in rankings.
- Pass structure on Base still serializes remat→compare→store × K; regkeep
  removes that floor.
- Archived E = 256 climb (regkeep 534 gross / 282 net) stays in
  `../exploration.md`.

## 6. Exploration Notes

- Op-matched remat spelling: DSL already emits `s[tid]` coalesced at this
  cell (resolved at E = 256 from kernel.cpp; unchanged at E = 2048).
- E = 256 Base/nosync/regkeep/regkeep+bar records retained under
  `runs/simt/*-e256-*` — not deleted.
