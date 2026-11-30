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

Fresh sv3d re-measure is **not reproduced in this environment** — the `ptodsl`/`ptoas.mlir` frontend is not wired for this user on pto-b10 (`ModuleNotFoundError: No module named 'ptodsl'`), and the historical VMI twin `sv3v` is red for the same reason. So the SIMD arm carries the **pinned Oct-15 rollup** (`reports/PASS_FAIL_PERF.md`, tilelang remat tip `a3012088`, Ascend950PR_9599):

| case | simt µs | SIMD-DSL µs | wall ratio (simt/DSL) | VF ratio (simt/DSL) |
|------|--------:|------------:|----------------------:|--------------------:|
| M24 VL64 K16 keep | 6.79 | **3.14** | **2.16×** | **11.1×** |
| M32 VL64 K16 split_cm16 | 7.79 | **6.88** | **1.13×** | **1.61×** |

- SIMD wins both wall and VF cycles; the advantage is large for the small tile (M=24) and narrows for the split arm (the DSL's vload-per-K is also reload-heavy, and two chunk flushes per M=32 add DSL-side tax).

**rooftop / instr mix / running IPC for the SIMD arm = MISSING** — next-cmd to fill: run a ptoas-vmi cce-st / `sv3d_gemv_partial_keep.py` case under `sim_dsl.sh` with the ptodsl venv and harvest `instr_exe.csv` + `trace.json`, then `python -m scripts.st_report plot --st sv3`.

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

**SIMD arm overlay = MISSING** — next-cmd: (as §4) harvest sv3d `instr_log.dump` + rerun `plot --st sv3`.

---

## 8. Per-segment opcode mix + stage mid-IPC

Both-arm compare is not closed (SIMD dump missing), so §8.1/§8.2 are partially filled for the SIMT arm only. Segmentation uses the `simt` frontend convention (load = LDS, compute = FFMA/F2F, store = STS; no reduce/scale stage in a GEMV):

| segment | defining op | m32 keep issues | m32 split issues |
|---------|------------|----------------:|-----------------:|
| S_load  | LDS.32 | 528 | 544 |
| S_eltwise/compute | FFMA (+F2F) | 1024 (+528) | 1024 (+544) |
| S_store | STS | 32 | 32 |

Stage **mid-IPC** (shared harness `STAGE_TAXONOMY` does not define a `simt_asc` frontend map, so the window = first→last issue of the defining op, overlap OK):

| case | S_load mid-med | S_compute mid-med | S_store mid-med |
|------|---------------:|------------------:|----------------:|
| m32 keep | ~0.30 (LDS window) | ~0.30 (FFMA window) | low (32 issues) |

*No walls invented — S_compute and S_load windows overlap in this fused reload loop; the whole-body mid-med is the honest single number (0.30).*

## 9. ISA mix SIMT vs SIMD (per N×4B → el/cyc bridge)

**MISSING** for the SIMD arm (no sv3d dump). SIMT side (m32 keep, N=32, E=2048):

| family | ops | ops_per_N (call_count ÷ E/N) |
|--------|-----:|-----------------------------:|
| load (LDS) | 528 | 8.25 |
| store (STS) | 32 | 0.5 |
| compute (FFMA+F2F) | 1552 | 24.25 |
| pred/addr tax (IADD/LEA/SHFI/IMAD/ISETP/BRANCH) | ~181 | ~2.8 |

Bridge is not concluded until the SIMD side is harvested; do not quote a pred/meas ratio until then.

---

## 10. Conclusion

| arm | el/cyc | status |
|-----|-------:|--------|
| SIMD PTO-DSL best (sv3d) | (historical) wall 2.16× / VF 11.1× over simt (m24) | pinned Oct-15; fresh VF MISSING |
| SIMT Ascend default | **0.2355** (m32 keep) | fresh, PASS |
| SIMT SoftLib | — | deferred |

- **SIMD ÷ SIMT (wall)** = 3.14 / 6.79 = **0.46×** (SIMD faster) for m24 keep; **6.88 / 7.79 = 0.88×** for m32 split (historical pin).
- **Simt VF ÷ DSL VF = 11.1×** (m24) / **1.61×** (m32 split) (historical pin).
- SIMT default is LDS-latency-bound at ~11.8 % of its 2.0 el/cyc FFMA roof; the split arm is a further −6 % (chunk-loop + membar tax) with no MAC savings, so `keep` is the SIMT SoT for this shape.

The headline is the **reload-heavy SIMT default's low el/cyc** and the **SIMD vreg keep + vload** advantage: the VL-resident SIMD body avoids the per-thread LDS/F2F address-math and reload latency that dominate the SimtVF lowering.

*SIMD arm fresh SIMD el/cyc + PR9 overlay remain MISSING (ptodsl env); SIMT SoftLib deferred. See `EXPLORATION_TRACE.md`.*