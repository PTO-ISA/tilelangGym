# SV3 — GEMV / thin-GEMM loop-carried fp32 partial-sum RF stress

**Format:** [`docs/ST_REPORT_FORMAT.md`](../../docs/ST_REPORT_FORMAT.md).
**Primary metric:** el/cyc = elements / VF cycles (name which VF). Never invent numbers; gaps are marked.

---

## 1. Aims

Quantify the sensitivity of a batched strip / thin GEMM to **loop-carried fp32 partial-sum RF residency**:

```
Acc[M, VL] += A[k, M, VL] * x[k]     (x[k] broadcast)   for k = 0..K-1
Out[M, VL]  = Acc
```

- `keep`  — Acc[M, VL] stays live in fragment RF across the whole outer K; A tile (`a_ub`) and the scalar `x[k]` are **re-loaded from shared every K** (not kept).
- `split` — Acc[CM, VL] stays live across K; an outer chunk loop flushes each CM chunk to `out_ub` once, so the shared-barrier tax is O(num_chunks), not O(K).

Aims are **not** to re-tune the GEMV itself, but to measure:
1. the SIMT-Ascend-default el/cyc + IPC + instruction mix of the reload-heavy (A-reload-each-K) schedule, and
2. the SIMD PTO-DSL advantage over that default.

## 2. Test-case design

| Axis | Choice |
|------|--------|
| Shape | M ∈ {24, 32}, **VL=64**, **K=16**, **T=32** (SimtVF warp) |
| Datatype | A, x = **fp16** (shared); Acc, Out = **fp32** (fragment RF) |
| Arms | `keep` (Acc live across K) · `split_cm16` (chunk M=16, flush/chunk) |
| Pass criteria | opsim gold `PASS maxabs=0.0` (exact for the fp16→fp32 accumulate, `rtol/atol=2e-2`); el/cyc from measured VF_cyc |

**Gate cases (simt-asc):**

| tag | arm | M·VL = E | simt-asc status |
|-----|-----|---------:|-----------------|
| `sv3_m24_vl64_k16_t32_keep` | keep | 1536 | **PASS** |
| `sv3_m32_vl64_k16_t32_keep` | keep | 2048 | **PASS** |
| `sv3_m32_vl64_k16_t32_split_cm16` | split | 2048 | **PASS** |

The M=32 split case requires `M % CM == 0` (guard dropped for the DSL/VMI twins; oneshot uses 32/16).

---

## 3. Layout and schedule (SIMT and SIMD)

### 3.1 SIMT Ascend default (`simt-asc`, `T.SimtVF T=32`)

- A `(K=16, M, 64)` fp16 and x `(16,)` fp16 are `T.copy`'d into `shared.dyn` (UB): A = 64 KB (32×64×16×2 B), x padded to 32 B.
- **Acc is `local.fragment` fp32 (M×64 = 8 KB across the 32-thread warp = 64 fp32/thread)** — this is the "KEEP" of the study; no spill.
- Inner schedule (from the lowered bisheng source) — per K iteration:
  ```
  LDS.32   a_ub[k, i, 2·tid : 2·tid+2]      // uint1 = 2×fp16 shared load
  F2F      __half22float2(...)               // fp16×2 -> float2
  FFMA     acc[i, {2·tid, 2·tid+1}] += ... * xk
  ```
  i.e. **LDS.32-width A reload** (2 fp16 per thread per load), then F2F, then **2 FFMA** per load. x is cast to fp32 once per K into `local.var`.
- **STS 32** at the end: `out_ub[i, {2·tid,2·tid+1}] = acc` flushed once (keep) / once per chunk (split).

### 3.2 SIMD PTO-DSL (`sv3d` twin, handwritten)

- Acc held as **M VL-wide fp32 vregs** (same "keep across K" semantics).
- Per K: scalar `xk` broadcast (`vbrc(vload(x_ub,k,size=1))`), then per row `a = vload(a_ub, ...)` · `acc[m] = vadd(acc[m], vmul(a, xk))` — **A reloaded every K**, same reload-heavy motif.
- `split` flushes each CM-chunk to UB with a chunk-boundary `mem_bar("VST_VLD")`.

*(sv3v `simd-pto` Via `T.SimdVF` is red — see §Trail and VERDICT.)*

---

## 4. SIMD PTO-DSL performance

**Fresh re-measure 2026-12-11** (pto-b10, `cann_91b3` / Ascend950PR_9599, `vmi018` ptodsl venv). This **supersedes** the pinned Oct-15 rollup (`reports/PASS_FAIL_PERF.md`, tilelang tip `a3012088`) — the ptodsl frontend is now importable and all three sv3d arms run PASS under `sim_dsl.sh` (gold `maxabs=0.0`). el/cyc = E / VF_cyc, VF_cyc = the `VF` wrapper row in `core0.veccore0_instr_exe.csv`.

| case | E = M·VL | VF_cyc | **el/cyc** | wall µs | mid-med IPC (W=20) | note |
|------|---------:|-------:|-----------:|--------:|-------------------:|------|
| m24 keep | 1536 | 824 | **1.864** | 3.14 | **1.9** | clean — 24 fp32 vregs live |
| m32 keep | 2048 | 16230 | **0.126** | 12.29 | 0.0 (bursty) | **SPILL — 156 `RV_SMEM_BAR`** |
| m32 split_cm16 | 2048 | 6469 | **0.317** | 6.88 | 0.0 (bursty) | clean — 16 vregs/chunk |

**The headline is the SIMD register cliff, not a flat DSL win.** `keep` holds `Acc[M]` as M VL-fp32 vregs. At M=24 that is 24 vregs — fits the vector RF, the VL loop stays tight (mid IPC 1.9, **93% of the 2.0 el/cyc roof**). At M=32 it is 32 vregs — the compiler **spills** the partial sums to UB: the dump shows **156 `RV_SMEM_BAR`** (RVECST-pipe barriers) that serialize the accumulate to ~0 running IPC and collapse el/cyc to **0.126 — slower than the SIMT default (0.2355)**. `split_cm16` (chunk M=16 → 16 vregs/chunk, flush once per chunk) avoids the spill entirely and **recovers to 0.317** (2.5× over the spilled keep).

**Instruction mix (per case, vector + scalar tax):**

| op (pipe) | m24 keep | m32 keep | m32 split |
|-----------|---------:|---------:|----------:|
| `RV_VLDS` (RVECLD, A reload) | 368 | 508 | 496 |
| `RV_VMUL` (RVECEX) | 384 | 512 | 512 |
| `RV_VADD` (RVECEX) | 384 | 512 | 512 |
| `RV_SMEM_BAR` (RVECST) | **0** | **156** | **0** |
| `RV_VLDI` / `RV_VSTI` / `RV_VDUP` | 32/16/16 | 98/82/16 | 48/16/32 |
| scalar (SMOVI/SMOVK/MOV_IMM/…) | ~530 | ~470 | ~430 |

**Theory roof (same layout + mapping, RVECEX-bound):** `RV_VMUL` + `RV_VADD` are the binding pair — K·M·2 vector ops at VL=64, 1 IPC ⇒ `roof = E / (K·M·2) = 2.0 el/cyc` for both M (E and the op count scale together).

- m24 keep: 1.864 / 2.0 = **93%** of roof (near-bound; the A-vload latency is almost fully hidden).
- m32 split: 0.317 / 2.0 = **16%** (A-reload-each-K dependency + chunk-loop scalar overhead dominate).
- m32 keep: 0.126 / 2.0 = **6%** (spill-bound).

**Sensitivity:** M 24→32 keep drops 1.864 → 0.126 (−93%, register cliff); the split arm at M=32 is the correct shape and lands at 0.317 (vs SIMT split 0.2208, 1.43×). Wall time mirrors the VF cycles (3.14 / 12.29 / 6.88 µs); note the fresh SIMT wall (3.74 µs m24) is much faster than the old 6.79 µs pin, so the *wall* ratio no longer favours the DSL as strongly as the Oct-15 rollup implied.

---

## 5. SIMT (Ascend default) lowering performance

Fresh measured 2026-11-30, **cann_91b3 / Ascend950PR_9599** opsim (`common_asc_harness` + `run_opsim_generic`), gold `PASS maxabs=0.0`.

| case | E = M·VL | VF_cyc | **el/cyc** | issues | mean IPC (body) | mid-med IPC (W=20) |
|------|---------:|-------:|-----------:|-------:|---------------:|-------------------:|
| m24 keep | 1536 | 6729 | **0.2283** | 1746 | 0.2815 | 0.30 |
| m32 keep | 2048 | 8696 | **0.2355** | 2298 | 0.2762 | 0.30 |
| m32 split_cm16 | 2048 | 9277 | **0.2208** | 2459 | 0.2656 | 0.25 |

**Instruction mix (per warp, m32 keep) — FFMA-dominant reload schedule:**

| op | count | role |
|----|------:|------|
| SIMT_FFMA | 1024 | core MAC (32×64×16 / 32 threads = 1024) |
| SIMT_LDS | 528 | **LDS.32** A+x reload each K |
| SIMT_F2F | 528 | fp16×2 → fp32 conversion (`__half22float2`) |
| SIMT_IADD/LEA/SHFI/IMAD | ~148 | address math |
| SIMT_STS | 32 | Acc flush (once, keep) |
| SIMT_ISETP_I/BRANCH | 32 | K-loop predicate/branch |

**LDS width = 32-bit** (each LDS pulls 2 fp16; 528 LDS × 32 threads × 4 B ≈ 67.6 KB ≈ A(64 KB) + x). Prefer **LDS.32** here — widening to LDS.64 would halve the reload count only if the acc update were re-shaped to 4-wide; not the shipped layout.

**Theory roof (same layout + mapping):** the binding op is the FFMA pipe.
```
FFMA-bound roof = M·VL·K / (T · 1 op/cycle) = E·K/T = 2048·16/32 = 1024 cyc
               → roof = E / 1024 = T/K = 2.0 el/cyc
```
Measured 0.2355 ≈ **11.8 % of the 2.0 el/cyc FFMA roof**. The gap is **LDS→F2F→FFMA load-latency**, not throughput: 8696 cyc / 1024 FFMA = **8.49 cyc/FFMA**, i.e. ~7.5 stall cycles per FFMA — the A-reload-each-K dependency is not prefetched, and the loop-carried fp32 acc serializes the FFMA chain. (An LDS-throughput roof would be 528 cyc → 3.88 el/cyc; that is **not** the binding resource.)

**Sensitivity:**
- M = 24 → 32 (keep): el/cyc 0.2283 → 0.2355 (+3 %; larger tile amortizes the fixed K-loop / STS epilogue).
- keep → split_cm16 (M=32): 0.2355 → 0.2208 (−6 %; added chunk-loop IADD/LEA + `if` guard + per-chunk STS, with no MAC savings).

---

## 6. SIMT hand-craft (SoftLib) analysis

**Deferred** — `benches/sv3/VERDICT.md` keeps `simt-pto` SoftLib out of SV3 scope. No SoftLib rows here; do not crown a SoftLib arm without a measured `__simt_vf__` hand-craft run.

---

## 7. Running IPC + PR9 overlay figures

For the **SIMT Ascend-default arm** (fresh opsim dump → `trace.json` + `instr_exe.csv`), dual-pane `opcode_lanes_ipc` overlays are generated (W=20, `(t−W, t]`), `lane_mode=all_isa_groups`, `lane_coverage=1.0`:

| arm case | mid-med IPC (W=20) | mean IPC body | plot |
|----------|-------------------:|--------------:|------|
| m24 keep | 0.30 | 0.2815 | [`report/plots/simt_asc_m24keep_running_ipc_pr9.png`](report/plots/simt_asc_m24keep_running_ipc_pr9.png) |
| m32 keep | 0.30 | 0.2762 | [`report/plots/simt_asc_m32keep_running_ipc_pr9.png`](report/plots/simt_asc_m32keep_running_ipc_pr9.png) |
| m32 split_cm16 | 0.25 | 0.2656 | [`report/plots/simt_asc_m32split_running_ipc_pr9.png`](report/plots/simt_asc_m32split_running_ipc_pr9.png) |

The lanes show every present ISA group (LDS, F2F, FFMA, STS, IADD/LEA/SHFI/IMAD address-math, ISETP_I/BRANCH, END) — not an IPC-only or compute-only thin set. peak IPC 0.65 (keep) / 0.75 (split).

**SIMD arm overlays (fresh 2026-12-11):**

| arm case | mid-med IPC (W=20) | mean IPC body | plot |
|----------|-------------------:|--------------:|------|
| m24 keep | **1.90** | 2.17 | [`report/plots/simd_dsl_m24_keep_running_ipc_pr9.png`](report/plots/simd_dsl_m24_keep_running_ipc_pr9.png) |
| m32 keep (spilled) | 0.0 (bursty) | 0.169 | [`report/plots/simd_dsl_m32_keep_running_ipc_pr9.png`](report/plots/simd_dsl_m32_keep_running_ipc_pr9.png) |
| m32 split_cm16 | 0.0 (bursty) | 0.365 | [`report/plots/simd_dsl_m32_split_running_ipc_pr9.png`](report/plots/simd_dsl_m32_split_running_ipc_pr9.png) |

The SIMD lanes show the vector ISA groups (`VLDI`/`VLDS` loads, `VMUL`/`VADD`/`VDUP` compute, `VSTI`/`VSTS` stores, scalar `SMOVI`/`SMOVK`); the m32-keep overlay additionally shows the `SMEM_BAR`/`SSTI`/`SLDI` spill lanes that mark the register cliff. m24 keep runs a tight ~1.9 mid-IPC VL loop (peak 3.3); both m32 arms are **bursty** — the A-vload-per-K dependency and chunk-loop scalar tax empty most 20-cycle windows (median window 0), so the honest running-IPC figure is the body mean (0.169 / 0.365), not the mid-med.

---

## 8. Per-segment opcode mix + stage mid-IPC

Both-arm compare is now closed (SIMD dump harvested fresh). Segmentation: `simt` frontend (load = LDS, compute = FFMA/F2F, store = STS) vs `simd` frontend (load = VLDS/VLDI, compute = VMUL/VADD, store = VSTI/VSTS); no reduce/scale stage in a GEMV (S_reduce is N/A for both).

| segment | defining op (simt) | m32 keep | m32 split | defining op (simd) | m32 split |
|---------|--------------------|---------:|----------:|--------------------|----------:|
| S_load  | LDS.32 | 528 | 544 | VLDS+VLDI | 544 |
| S_compute/S_eltwise | FFMA (+F2F) | 1024 (+528) | 1024 (+544) | VMUL+VADD | 1024 |
| S_store | STS | 32 | 32 | VSTI+VSTS | 32 |

Stage **mid-IPC** (defining-opcode first→last issue window, overlap OK; SIMT uses the fused-body convention, SIMD uses the `simd` STAGE_TAXONOMY → staged PNGs):

| case | S_load window | S_eltwise window | S_store window |
|------|--------------:|-----------------:|---------------:|
| SIMT m32 keep | ~0.30 (LDS) | ~0.30 (FFMA) | low (32 issues) |
| SIMD m24 keep | ~1.9 (VLDI) | ~1.9 (VMUL) | low |
| SIMD m32 split | bursty (VLDS) | bursty (VMUL) | low |

*No walls invented — SIMT S_compute/S_load windows overlap in the fused reload loop (honest body mid-med 0.30); SIMD m32 arms are bursty (§7). The SIMD compute stage is 1024 VL-ops vs the SIMT 1552 (1024 FFMA + 528 F2F) — the DSL drops the fp16→fp32 F2F conversion tax the SIMT lowering pays, at the cost of the A-vload-per-K vs the SIMT per-thread LDS.*

## 9. ISA mix SIMT vs SIMD (per N×4B → el/cyc bridge)

Both arms harvested (m32, N=32, E=2048 → E/N = 64):

| family | SIMT ops | ops_per_N | SIMD ops | ops_per_N |
|--------|---------:|----------:|---------:|----------:|
| load | 528 (LDS) | 8.25 | 544 (VLDS+VLDI) | 8.50 |
| store | 32 (STS) | 0.50 | 32 (VSTI+VSTS) | 0.50 |
| compute | 1552 (FFMA+F2F) | **24.25** | 1024 (VMUL+VADD) | **16.00** |
| pred/addr tax | ~181 (IADD/LEA/SHFI/IMAD/ISETP/BRANCH) | ~2.8 | ~830 (SMOVI/SMOVK/MOV_IMM/INSERT/ADD/…) | ~13.0 |

Bridge (pred el/cyc ≈ IPC_body × N/ops_per_N): SIMT pred **0.276 × 32/24.25 = 0.364** vs measured 0.2355 (~65%); SIMD m32 split pred **0.365 × 32/16.0 = 0.730** vs measured 0.317 (~43%). The DSL computes the MAC in **16.0 ops/N vs the SIMT 24.25** (VL=64 vector ops, no F2F conversion) but incurs **~4.6× the scalar/setup tax** (13.0 vs 2.8 ops/N) — most of it `RV_SMOVI`/`RV_SMOVK` register-setup moves (the `RV_SMOVI` burst issues at ~0 busy cycles, i.e. largely hidden), the rest the A-vload-per-K index math the SIMT warp amortises into shared lanes. Bridge is a shape estimate, not a wall.

---

## 10. Conclusion

| arm | el/cyc | status |
|-----|-------:|--------|
| SIMD PTO-DSL best (sv3d m24 keep) | **1.864** | fresh, PASS |
| SIMT Ascend default | **0.2355** (m32 keep) | fresh, PASS |
| SIMT SoftLib | — | deferred |

- **Fresh both-arm VF ratio (simt VF ÷ DSL VF):** m24 keep **8.17×** (6729/824); m32 keep **0.54×** (DSL slower — spill); m32 split_cm16 **1.43×** (9277/6469). The Oct-15 pin (11.1× / 1.61×) is **superseded**: the fresh SIMT lowering on cann_91b3 is much faster than the old 6.79 µs pin, and the m32-keep DSL arm now reveals the register cliff the pin never covered.
- **The headline is the SIMD register cliff, not a flat DSL win.** `keep` is the SIMT SoT (0.2355) but for the DSL it only wins while `Acc` fits the vector RF: m24 keep 1.864 (93% of its 2.0 roof), m32 keep **collapses to 0.126** on a 32-vreg spill (156 `RV_SMEM_BAR`), and only `split_cm16` (16 vregs/chunk) recovers the M=32 shape to 0.317.
- SIMT default is LDS-latency-bound at ~11.8 % of its 2.0 el/cyc FFMA roof; the split arm is a further −6 % (chunk-loop + membar tax) with no MAC savings, so `keep` remains the SIMT SoT for this shape.

The reusable lesson is the **register-file boundary as the schedule lemma**: for a partial-sum `Acc[M]` held in VREGs, keep is optimal only while M ≤ the RF width (~24 fp32 VL-vregs here); past it, chunking to CM ≤ RF-width (split) is mandatory, and the spilled keep is worse than the SIMT baseline it was meant to beat.

*SIMT SoftLib deferred (per VERDICT). See `EXPLORATION_TRACE.md`.*