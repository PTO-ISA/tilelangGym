# CF2 (remat + kill-in-shared) — ANALYSIS

- Kernel: iterative threshold kill. Each pass k rematerializes `scores` from
  shared, compares against scalar `thr[k]`, kills into the shared home
  `s[i] = (scores[i] > thr[k]) ? NEG : s[i]`; a final copy publishes `Out`.
  f32 in/out.
- Shape: **E = 2048**, K ∈ {1, 8}; **focus shape E = 2048, K = 8.**
  (Earlier E = 256 pass archived in `exploration.md` — not deleted.)
- Sources: `original/cf2_remat_thresh_kill_shared.py` (SIMT, Ascend),
  `original/cf2v_remat_thresh_kill_shared.py` (SIMD, PTO). Kept climb bodies
  under `climb/`.
- Numbers: recordings on this machine (`runs/<kind>/*-e2048-*/logs/`, three
  veccore0 files each).

---

## 1. The math

```text
for k in 0..K-1:
  scores[i] = s[i]                              # remat: reload from shared
  s[i] = (scores[i] > thr[k]) ? NEG : s[i]      # kill into the shared home
Out[i] = s[i]
```

- `NEG = -3.402823e38`. Kills accumulate across passes.
- In exact math `scores[i] = s[i]` is a no-op — the kill can read `s[i]`
  directly. The scratch exists so the *body* has a remat step (the case's
  publish tax). Golden: `max_abs = 0` at atol=rtol=1e-5 for every schedule.

---

## 2. The two implementations

Base remat bodies live in `original/`. The **kept** schedules below are the
published best cases (VF windows in §6).

### 2.1 SIMT — regkeep (kept)

`T.SimtVF(threads=256)` → 8 warps, 8 el/thread. Load once into a fragment,
kill in registers across K, publish once. Compiled with
`tl.disable_thread_storage_sync`. Source `climb/cf2_regkeep.py`. VF **648**.

```python
with T.SimtVF(threads=threads):
    val = T.alloc_fragment((E,), "float32")
    for i in T.Parallel(E):
        val[i] = s[i]
    for k in T.serial(K):
        thr = thr_ub[k]
        for i in T.Parallel(E):
            if val[i] > thr:
                val[i] = NEG
    for i in T.Parallel(E):
        out_ub[i] = val[i]
```

Base remat (superseded): every pass reloads `s[i]` and predicated-stores
the kill into shared; compiler barriers between remat and kill (64 BAR at
K=8). VF 2946.

### 2.2 SIMD — kill-direct (kept)

`T.SimdVF(lanes=64)` → 32 vectors per `Parallel(E)`. Kill straight out of
shared `s` — no remat scratch. Source `climb/cf2v_kill_direct.py`. VF **580**.

```python
with T.SimdVF(lanes=lanes):
    for k in T.serial(K):
        thr = thr_ub[k]
        for i in T.Parallel(E):
            s[i] = T.Select(s[i] > thr, T.float32(NEG), s[i])
    for i in T.Parallel(E):
        out_ub[i] = s[i]
```

Base remat (superseded): `scores[i] = s[i]` lowers as VLD+VST into a shared
scratch — **doubles store traffic** (VST 544 vs math's 288). VF 5132.

---

## 3. Baseline (pre-climb)

| run | VF (cyc) | span (cyc) |
| --- | ---: | ---: |
| SIMT remat t32 K=8 | 10034 | 12151 |
| SIMT remat t128 K=8 | 3604 | 5709 |
| **SIMT remat t256 K=8 (best)** | **2946** | **5052** |
| SIMT remat t512 K=8 | 2957 | 5067 |
| SIMT remat t1024 K=8 | 2978 | 5103 |
| SIMT remat t256 K=1 | 793 | 2924 |
| SIMD remat l64 K=8 | 5132 | 7235 |
| SIMD remat l64 K=1 | 1137 | 3241 |

Best SIMT thread **256** (same as CF1 at N=2048). Full sweep:
`Analysis.baseline.md`.

---

## 4. The schedule climb

### SIMD-1 — kill-direct (Op-matched): **KEPT**

Kill straight out of `s[i]` — no remat scratch. VF **580** vs Base 5132
(8.8×). VST 544→288; SMEM_BAR 265→9.

Body `climb/cf2v_kill_direct.py`. Run
`runs/simd/killdirect-e2048-k8-l64/logs/`.

### SIMT-1 — no-sync: **KEPT**

`tl.disable_thread_storage_sync` — 64 barriers → 0. VF **2097** vs Base
2946.

### SIMT-2 — regkeep: **KEPT** (best SIMT)

Load once, kill in registers (FSETP+SEL), publish once. VF **648** vs Base
2946 (4.5×). Matches CF1 KEEP's window at the same shape.

Bodies: `climb/cf2_nosync.py`, `climb/cf2_regkeep.py`. Runs under
`runs/simt/{nosync,regkeep}-e2048-k8-t256/logs/`.

---

## 5. Single-op lines

Cited from the registry / CF1 (same opcodes) — **not re-run** for the
resize. Details: `simt-uarch/simt-uarch.md`, `simd-uarch/simd-uarch.md`.

| Op | Expected @ chart cell |
| --- | ---: |
| SIMT_LDS | 76.38 B/cyc @ t256 |
| SIMT_FSETP | 25.60 el/cyc @ t256 (regkeep ceiling 37.7) |
| SIMT_STS | 92.30 B/cyc @ t256 |
| SIMT_SEL | 26.01 el/cyc @ t256 (regkeep ceiling 38.2) |
| RV_VLD / RV_VST | pops 1/cyc, L=10 (~225 B/cyc) |
| RV_VDUPS | 7 cyc/issue |
| RV_VCMP_LT / RV_VSEL | pops 1/cyc, L=9 |

---

## 6. Performance analysis

### 6.1 Method ladder

| Schedule | VF (cyc) | el/cyc | vs Base |
| --- | ---: | ---: | ---: |
| SIMT Base t256 | 2946 | 0.70 | 1.00 |
| SIMT no-sync | 2097 | 0.98 | 0.71 |
| SIMT regkeep | **648** | **3.16** | **0.22** |
| SIMD Base l64 | 5132 | 0.40 | 1.00 |
| SIMD kill-direct | **580** | **3.53** | **0.11** |

### 6.2 Roof

| roof (focus) | serial | achieved | schedule |
| --- | ---: | ---: | --- |
| SIMT (regkeep work) | ≈1466 (dual-issue min ≈836) | **648** | regkeep |
| SIMD (kill-direct work) | ≈1393 | **580** | kill-direct |

Both kept schedules land **below** their serial bounds via pipe overlap
(SIMT FSETP‖SEL; SIMD VCMP‖VSEL).

### 6.3 Head-to-head (kept schedules)

| metric | SIMT regkeep | SIMD kill-direct | winner |
| --- | ---: | ---: | --- |
| VF | 648 | **580** | SIMD |
| el/cyc | 3.16 | **3.53** | SIMD |
| issues in window | 1330 | 1153 | SIMD |
| golden | PASS (0.0) | PASS (0.0) | tie |

**SIMD kill-direct wins the focus shape.** Consistent with CF1 after KEEP /
RFRES (SIMD 411 vs SIMT 620) — the vector pipe owns this kernel once the
remat tax is removed. A further SIMD RFRES (register-resident SSA, no
SMEM_BAR) is the natural next try (CF1/CF3 path); not run this pass.

### 6.4 Running IPC

![SIMT Base](plots/base-simt-e2048-t256-instr.png)

![SIMT regkeep](plots/regkeep-simt-e2048-t256-instr.png)

![SIMD Base](plots/base-simd-e2048-l64-instr.png)

![SIMD kill-direct](plots/killdirect-simd-e2048-l64-instr.png)

---

## 7. What changed vs E = 256

| | E=256 (archived) | E=2048 (published) |
| --- | ---: | ---: |
| SIMT Base best | 757 @ t256 | 2946 @ t256 |
| SIMT regkeep | 534 gross / 282 net | **648** (residual ≈22) |
| SIMD Base | 846 | 5132 |
| SIMD kill-direct | 326 | **580** |
| Retire residual | up to 252 on short bodies | **16–22** (gone) |
| Base vs serial | 2.52× | 1.23× |

E = 2048 gives the occupancy the LDS size cell needs; the E = 256 residual
anomaly does not repeat. Absolute VF grows with work, but el/cyc on the
kept schedules rises (regkeep 0.91→3.16 net; kill-direct 0.79→3.53).

---

## 8. Limitations

- Regkeep FSETP/SEL Eff/Exp > 1 vs drained registry — study ceiling raised
  (CF1 precedent); registry rows unchanged.
- Kill-direct still re-reads shared every pass (VLD 288); RFRES would cut
  further.
- Single-op microbenches not re-run at E = 2048 — lines cited from CF1 /
  archived CF2 climbs.

## 9. Artifacts

| path | content |
| --- | --- |
| `Analysis.baseline.md` | E=2048 bodies, thread sweep, baseline cells |
| `exploration.md` | archived E=256 baseline + climb |
| `flow-note.md` | audit trail (incl. resize + parallel-record thrash) |
| `simt-uarch/`, `simd-uarch/` | single-op cites + theoretical models |
| `climb/` | kept bodies (kill-direct, nosync, regkeep) |
| `runs/{simt,simd}/*-e2048-*/logs/` | three veccore0 files each |
| `plots/*e2048*` | Instr IPC charts |
| `sweep_e2048.py`, `climb_e2048.py` | parallel runners (record capped at 2–3) |
