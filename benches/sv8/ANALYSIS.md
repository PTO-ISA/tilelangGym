# SV8 analysis

- Case SV8, group-scale broadcast. Formula match: `group-scale-broadcast` (`Analysis.baseline.md`).
- Uarch rates: `simt-uarch/simt-uarch.md` (SIMT, CCE cells) and `simd-uarch/simd-uarch.md` (SIMD). Theoretical models: `simt-uarch/SV8-theoretical-simt.md` and `simd-uarch/SV8-theoretical-simd.md`.
- Ladder and discarded tries: the exploration sections of the two theoretical files.

## 1. Test-case design

- `X[R, C]` fp16 in, `Out[R, C]` fp16 out. `G` is the group width, `CG = C / G`.
- `scale[i, g] = max(1e-6, max |X[i, g*G : (g+1)*G]|)`; `Out[i, j] = X[i, j] * (1 / scale[i, j // G])`.
- One element is one value of `X`. VF is the `VF_SIMT` (SIMT) or `VF` (SIMD) window, `completion − start + 1`. el/cyc = `8192 / VF`.
- Case set: the focus shape `R=64, C=128, G=16`. SIMT threads 128 / 256 / 512 / 1024. SIMD lanes 64, no thread sweep.
- Baseline best SIMT thread is **512** (live sweep, `Analysis.baseline.md`). The kept schedule (Warp reduce, software-pipelined arm `warp_reduce3`) was swept again on the same shape and keeps **1024**.
- Both kept runs matched the reference with max abs 0.

**Table 1. Kept cells on the focus shape.**

| Mode | Schedule | Cell | VF | el/cyc | Run |
| --- | --- | --- | ---: | ---: | --- |
| SIMT | Warp reduce WR3 (pipelined) | thread 1024 | 2577 | 3.18 | `runs/simt-warp_reduce3-r64c128g16-t1024/logs/` |
| SIMD | Base | lanes 64 | 917 | 8.93 | `runs/simd-live-r64c128g16-t64/logs/` |

## 2. Layout and schedule

Kept schedules only. Discarded tries are in the theoretical files' exploration sections.

### SIMT: Warp reduce, software-pipelined (WR3, kept)

- Warp 32; lanes 0..15 own one element of the group (coalesced half); lanes 16..31 feed 0. At 1024, groups round-robin across 32 warps.
- `T.warp_reduce_max` lowers to `SIMT_REDUX`. No `abs_ub`, no `scale_ub`, no barriers.
- Software-pipelined: the next group's UB load is issued before the current group's REDUX/FDIV/FMUL/STS, so the ~40-tick UB load latency hides under compute. This lifted VF 2810 → 2577 (−8.3%); the non-pipelined spelling stays in `sv8_case3_bcast.py` as `warp_reduce` (arm `warp_reduce3` is the kept one).
- Tile always fits: `R*CG = 512` groups against 32 warps × 16 groups per warp.

```text
v = fp32(X[p0])                  # preload group 0 (lane < 16)
for k in 0 .. groups_per_warp-1:
  g = warp_id + k * n_warps
  if k+1 < groups_per_warp and lane < 16:
    v_nxt = fp32(X[p_next])      # load k+1 issued before group k's tail
  m = warp_reduce_max(abs(v))
  if lane < 16:
    Out[p] = fp16(v / max(m, 1e-6))
  v = v_nxt
```

### SIMD: Base (kept)

- Pack outside the VF: `xt[t, n]` float32, one lane owns one group (`t = 0..15`, `n = i*CG + g`).
- VF at lanes 64: `reduce_absmax` over `t` → `inv = 1 / max(scale, 1e-6)` (one `RV_VDIV` per 64-group strip) → `yt = xt * inv`. Unpack to `Out`.
- One VL strip is 64 consecutive groups; 8 strips cover `n = 0..511`.

## 3. SIMD performance

**Table 2. SIMD grid, lanes 64.** No thread sweep; the caption sweep is the one focus shape.

| Shape | Lanes | VF | el/cyc | Run |
| --- | --- | ---: | ---: | --- |
| R=64, C=128, G=16 | 64 | 917 | 8.93 | `runs/simd-live-r64c128g16-t64/logs/` |

Operation breakdown on Base. Issued amount = Count × issue width (load/store 256 B, arith 64 el; the 8-issue floor/divide opcodes move 512 el over the 8 strips). Busy is the union of `[issue, completion]` merged across strips, both ticks included, from `logs/instr.bin`.

**Table 3. SIMD Base breakdown, lanes 64.**

| Instruction | Count | Busy | Issued amount | Rate | Expected |
| --- | ---: | ---: | ---: | ---: | ---: |
| `RV_VLD` | 264 | 435 | 67584 B | 155.4 B/cyc | 256 B/cyc |
| `RV_VABS_FP` | 128 | 218 | 8192 el | 37.6 el/cyc | 64 el/cyc |
| `RV_VMAX` | 128 | 230 | 8192 el | 35.6 el/cyc | 64 el/cyc |
| `RV_VCMP_GT` | 8 | 56 | 512 el | 9.1 el/cyc | 64 el/cyc |
| `RV_VSEL` | 8 | 56 | 512 el | 9.1 el/cyc | 64 el/cyc |
| `RV_VDIV` | 8 | 138 | 512 el | 3.7 el/cyc | 32 el/cyc |
| `RV_VMUL` | 128 | 124 | 8192 el | 66.1 el/cyc | 64 el/cyc |
| `RV_VST` | 136 | 282 | 34816 B | 123.5 B/cyc | 256 B/cyc |

- `RV_VMUL` sits on its one-per-cycle line. Load, abs, max, and store run near half their lines.
- The 8 compares, selects, and divides are latency bands, not a full pipe (`simd-uarch/SV8-theoretical-simd.md`, Table 3).

## 4. SIMT performance

### Kept schedule

**Table 4. Warp reduce thread sweep, focus shape.** Text VF from the launch log; bin VF from `logs/instr.bin`. Rows t128–t512 are the non-pipelined `warp_reduce` arm; the kept t1024 row is WR3 (`warp_reduce3`), whose non-pipelined bin VF was 2810.

| threads | VF (text) | VF (bin) | Run |
| --- | ---: | ---: | --- |
| 128 | 11341 | — | `runs/simt-warp_reduce-r64c128g16-t128/logs/` |
| 256 | 6288 | — | `runs/simt-warp_reduce-r64c128g16-t256/logs/` |
| 512 | 3850 | 3819 | `runs/simt-warp_reduce-r64c128g16-t512/logs/` |
| **1024 (WR3)** | **2577** | **2577** | `runs/simt-warp_reduce3-r64c128g16-t1024/logs/` |

- Kept at thread **1024** (32 warps × 16 groups). WR3 bin VF 2577 → 3.18 el/cyc; the pipelining alone took bin VF 2810 → 2577 at the same thread count.
- 1.41× the SIMT serial sum 1830 (`simt-uarch/SV8-theoretical-simt.md`, Table 2).

### Operation breakdown

Issued amount = Count × issue width (half LDS/STS 64 B per warp issue, 16 lanes predicated; arith and converts 32 el; `REDUX` 32 el). Busy is the union of `[issue, completion]` merged across warps, both ticks included, from `logs/instr.bin` at thread 1024.

**Table 5. Warp reduce WR3 breakdown, thread 1024.**

| Instruction | Count | Busy | Issued amount | Rate | Expected |
| --- | ---: | ---: | ---: | ---: | ---: |
| `SIMT_LDS` | 512 | 2157 | 32768 B | 15.19 B/cyc | 96.99 B/cyc |
| `SIMT_F2F` | 1024 | 2236 | 32768 el | 14.65 el/cyc | 37.93 el/cyc |
| `SIMT_FMNMX_I` | 512 | 1830 | 16384 el | 8.95 el/cyc | 19.07 el/cyc |
| `SIMT_FDIV_I` | 512 | 2234 | 16384 el | 7.33 el/cyc | 27.63 el/cyc |
| `SIMT_FMUL` | 512 | 1981 | 16384 el | 8.27 el/cyc | 41.37 el/cyc |
| `SIMT_STS` | 512 | 2228 | 32768 B | 14.71 B/cyc | 99.45 B/cyc |
| `SIMT_REDUX` | 512 | 2204 | 16384 el | 7.43 el/cyc | — |

- Same counts as the non-pipelined spelling except `SIMT_F2F`: the pipelined preload holds each value in fp32 once, so the convert count drops 1536 → 1024 (the preload's `f2f` result is reused for abs, product, and store).
- `SIMT_LDS` busy tightened 2394 → 2157 and every band tracks the shorter VF 2577.
- `SIMT_REDUX` busy is 2204 — still the widest single opcode band, and the one opcode with no measured line.

Roof on the kept schedule, best-line variant: each row uses the fastest measured line for that opcode's dtype across the uarch sweeps (`simt-uarch/simt-uarch.md`). Work is the unique data movement: 16384 B in, 16384 B out, 16384 el converted, 8192 el absmax, 512 el reciprocals, 8192 products.

**Table 6. Roof, Warp reduce WR3 @1024.**

| Pipe | Work | Line | Term |
| --- | ---: | ---: | ---: |
| Load (`SIMT_LDS`) | 16384 B | 96.99 B/cyc | 169 |
| Store (`SIMT_STS`) | 16384 B | 99.45 B/cyc | 165 |
| Convert (`SIMT_F2F`) | 16384 el | 37.93 el/cyc | 432 |
| Absmax (`SIMT_FMNMX_I`) | 8192 el | 19.07 el/cyc | 430 |
| Reciprocal (`SIMT_FDIV_I`) | 512 el | 27.63 el/cyc | 19 |
| Products (`SIMT_FMUL`) | 8192 el | 41.37 el/cyc | 198 |
| **Roof (max)** | | | **432** |

- Roof 432 cycles (convert pipe). Measured WR3 VF 2577 is 6.0× the roof (was 6.5×).
- `SIMT_REDUX` has no line; its busy band 2204 is 86% of VF and is the largest part the roof does not model. Measuring a `SIMT_REDUX` line would sharpen this roof.
- The rest of the gap is setup, address math, and drain, which the roof does not model (`tilelang/techniques/roof-model.md`).

## 5. Running IPC

Issue rate = issues inside the VF window ÷ VF. The figure is the same count per bin of 20 (`visualization/instr-ipc.md`).

**Table 7. Issue rates on the kept schedules.**

| Mode | Schedule | Issues | Window | Issue rate |
| --- | --- | ---: | --- | ---: |
| SIMT | Warp reduce WR3 @1024 | 7264 | VF 2577 | 2.82 |
| SIMD | Base @64 lanes | 905 | RVEC body 499 | 1.81 |
| SIMD | Base @64 lanes | 905 | VF marker 1013 | 0.89 |

- The SIMD figure uses `--origin first`: tick 0 is the first `RVEC*` issue, so the table's 499-tick body window matches the figure. The ~485-tick front stall after `VF` sits outside that chart (`simd-uarch/SV8-theoretical-simd.md`, Figure 1 bullets).
- The kept SIMD VF is 917 (text dumps, `Analysis.baseline.md`). The 2026-12-07 re-record reads a 1013-tick `VF` marker with the same busy unions (Table 3 matches the theory note); the window is named where it is used.
- SIMD RVECEX IPC only; Warp IPC is refused outside SIMT `RVEC*`.

**Figure 1. Warp reduce WR3 (pipelined), RVECEX IPC, thread 1024.**

![SIMT Warp reduce WR3 Instr](plots/simt-warp_reduce3-t1024-instr.png)

**Figure 2. Warp reduce WR3 (pipelined), Warp IPC, thread 1024.**

![SIMT Warp reduce WR3 warps](plots/simt-warp_reduce3-t1024-warp.png)

**Figure 3. SIMD Base, RVECEX IPC, lanes 64.**

![SIMD Base](plots/simd-base-instr.png)

## 6. Hand-written / PTO-DSL

- Hand-written CCE: skipped (ask-first answer).
- PTO-DSL: `sv8d_case3_bcast.py` was accepted in ask-first and has no run in this study yet.

## 7. Head-to-head

Shape grid in two dimensions. Rows 2–3 scale the tile (R and C, G fixed); rows 4–5 widen the group (G, tile fixed). SIMT VF from the veccore0 dumps at thread 1024 (same pairing as `instr.bin`); SIMD VF from the 2026-12-08 records' `VF` marker, one convention within each batch. The warp_reduce-family rows (G=16/32) all use the kept WR3 pipelined arm; the G=64/128 rows are the `warp_g64` probe (no pipelined variant), thread 2048. 128×128 and 64×256 (N=16384) measured identical on both backends.

**Table 8. SIMT vs SIMD across shapes.**

| Shape (R×C, G) | Tile | SIMT VF | SIMD VF | SIMT/SIMD |
| --- | ---: | ---: | ---: | ---: |
| 64×128, G=16 | 8192 | **2577** | 917 | **2.81** |
| 128×128, G=16 | 16384 | **4827** | 1397 | **3.46** |
| 64×256, G=16 | 16384 | **4827** | 1397 | **3.46** |
| 64×128, G=32 | 8192 | **1227** | **847** | **1.45** |
| 64×128, G=64 | 8192 | 1669 (t2048) | 884 | 1.89 |
| 64×128, G=128 | 8192 | 1676 (t2048) | **871** | 1.92 |

Runs: `runs/simt-warp_reduce-r128c128g16-t1024/`, `runs/simt-warp_reduce-r64c256g16-t1024/`, `runs/simt-warp_reduce-r64c128g32-t1024/`, `runs/simt-warp_g64-r64c128g{64,128}-t{512,1024,2048}/`, `runs/simd-live-r{128c128,64c256}g16-t64/`, `runs/simd-live-r64c128g{32,64,128}-t64/`.

- Scale dimension (rows 2–3, 2× tile): SIMT el/cyc 3.18 → 3.39 (+7%, the pipelining hides more load latency on the larger tile); SIMD 8.93 → 11.72 (+31%, the fixed prologue amortizes). The gap widens from 2.81× to 3.46× because SIMD still gains more from scale.
- Group dimension (rows 4–6, tile fixed): G=32 more than doubles SIMT throughput — 3.18 → 6.68 el/cyc — because all 32 lanes go live (G=16 predicates half the warp). G=64 keeps 4.91 el/cyc with one fp16x2 per lane; G=128 holds 4.89 with two pairs and an in-thread max (probe arm, non-pipelined spelling).
- The gap narrows sharply along the group dimension: 2.81× (G=16) → 1.45× (G=32) → 1.89–1.92× (G=64/128). The half-warp predication was most of the SIMT tax; `REDUX` bands and the 32-lane issue width remain.
- SIMD VF is U-shaped in G (917 → 847 → 884 → 871). Per-strip overhead (floor + divide + loop control: 3 issues per 64-group strip) shrinks as strips get fewer, which lowers the body 499 → 429 at G=32; at G=64/128 the serial `VMAX` chain along `t` (latency 7 per step, one strip) loses ILP and the body grows again. A constant ~411-tick front stall sits in every VF and damps the total (`simd-uarch/SV8-theoretical-simd.md`, Figure 1 bullets). G=32 is the SIMD sweet spot here.

Thread sweep on the new shapes, 512 / 1024 / 2048 (`Table 4` method, one axis per sweep; `warp_reduce3` / WR3 on the G=16/32 shapes, `warp_g64` probe on G=64/128):

**Table 10. New-shape SIMT thread sweep.**

| Shape | t512 | t1024 | t2048 | Best |
| --- | ---: | ---: | ---: | --- |
| 128×128, G=16 | 6591 | **4827** | 5299 | 1024 |
| 64×256, G=16 | 6591 | **4827** | 5299 | 1024 |
| 64×128, G=32 | 1618 | **1227** | 1285 | 1024 |
| 64×128, G=64 | 1839 | 1678 | **1669** | 2048 |
| 64×128, G=128 | 1713 | 1683 | **1676** | 2048 |

- 1024 stays best on every WR3-swept shape (G=16/32); at G=64/128 the `warp_g64` probe still prefers 2048, by 9 and 7 cycles (0.5%, 0.4%).
- 2048 over-subscribes the G=16 shapes: 64 warps × 16 groups each vs 32 × 32 at 1024. The G≥64 shapes have only 64–128 groups, so extra warps still overlap `REDUX` latency.
- WR3 improves every swept cell over the non-pipelined arm: 128×128/64×256 G=16 best 5173 → 4827 (−6.7%), 64×128 G=32 best 1371 → 1227 (−10.5%).

### 7.1 SIMT/SIMD ratio across G, grouped by tile size

Two tiles per line (128×128 and 64×256 share `N = R*C = 16384` and measured identical, so one line covers both; 64×128 is `N = 8192`). SIMT cells use the kept WR3 pipelined arm (`runs/simt-warp_reduce3-r{128c128,64c256}g16-t{512,1024,2048}/`, `runs/simt-warp_reduce3-r{64c128,128c128}g32-t1024/`); SIMD cells are `runs/simd-live-r{64c128,128c128}g{16,32,64,128}-t64/` — all PASS max abs 0. VF values are extracted from each kept run's `core0.veccore0` dumps into `ratio-grid.json` (`ratio = SIMT VF / SIMD VF`; above 1 favors SIMD, below 1 favors SIMT).

**Table 8b. Ratio grid, VF cycles.**

| N | G | SIMT VF | SIMD VF | ratio |
| --- | ---: | ---: | ---: | ---: |
| 8192 (64×128) | 16 | 2577 | 917 | 2.81 |
| 8192 | 32 | 1227 | 847 | 1.45 |
| 8192 | 64 | 1669 | 884 | 1.89 |
| 8192 | 128 | 1676 | 871 | 1.92 |
| 16384 (128×128 ≡ 64×256) | 16 | 4827 | 1397 | 3.46 |
| 16384 | 32 | 2116 | 1230 | 1.72 |
| 16384 | 64 | 3167 | 1334 | 2.37 |
| 16384 | 128 | 3171 | 1451 | 2.19 |

**Figure 4. SIMT/SIMD ratio across G, one line per tile size.** Shaded band above the 1.0 line = SIMD better; below = SIMT better.

![SIMT vs SIMD ratio across G](plots/ratio-grid.png)

- SIMD wins every cell: ratios run 1.45–3.46, all above 1.
- The G=32 dip is the half-warp predication lifting: all 32 lanes go live and the ratio bottoms out (1.45 at N=8192, 1.72 at N=16384) — the closest SIMT gets to SIMD in this study.
- The ratio rises again at G=64/128 — the `warp_g64` probe pays an in-thread max over packed pairs per group while SIMD's per-strip overhead amortizes.
- The 16384 line sits above the 8192 line at every G: SIMD's fixed overheads amortize with tile size while SIMT scales linearly.


**Table 9. Instruction census on the kept schedules.** Size is the per-issue width; count is dump issues inside the VF window.

| Role | SIMT opcode | Per issue | Count | SIMD opcode | Per issue | Count |
| --- | --- | ---: | ---: | --- | ---: | ---: |
| Load | `SIMT_LDS` | 64 B | 512 | `RV_VLD` | 256 B | 264 |
| Convert | `SIMT_F2F` | 32 el | 1024 | — | — | — |
| Abs / max | `SIMT_FMNMX_I` + `SIMT_REDUX` | 32 el | 512 + 512 | `RV_VABS_FP` + `RV_VMAX` | 64 el | 128 + 128 |
| Floor (`1e-6`) | inside `SIMT_FMNMX_I` | — | — | `RV_VCMP_GT` + `RV_VSEL` | 64 el | 8 + 8 |
| Reciprocal | `SIMT_FDIV_I` | 32 el | 512 | `RV_VDIV` | 64 el | 8 |
| Multiply | `SIMT_FMUL` | 32 el | 512 | `RV_VMUL` | 64 el | 128 |
| Store | `SIMT_STS` | 64 B | 512 | `RV_VST` | 256 B | 136 |

- The census shows where the 2.81× comes from: the SIMD issues are 64 wide against 32 lanes and predicated halves, and the reciprocal collapses from 512 issues to 8.

Suggestions:

- Table 3: `RV_VMUL` already sits on its line; the SIMD headroom in this spelling is the eight divide/floor latency bands and the half-rate loads (`simd-uarch/SV8-theoretical-simd.md`, Table 3 and Table 4).
- Table 5: `SIMT_REDUX` is the widest band with no uarch line; a `SIMT_REDUX` burst cell would turn the Table 6 roof from best-line into a checked bound.
- Figure 3 / Table 7: the ~485-tick front stall before the first `RVEC*` is real but outside the published chart; worth one look before the SIMD climb.
- Section 6: the PTO-DSL body has no run yet; adding it would fill the third arm of Table 8.

## Appendix

- Toolchain. SIMT: Ascend backend, checkout `/home/onasismelchiorjeyakumar/workspace/tilelang`, venv `.venv`, `build/lib/libtilelang.so` already built (not rebuilt). SIMD: PTO backend, checkout `/home/onasismelchiorjeyakumar/workspace/simd_exploration/tilelang`, `ptoas` from that venv. CANN `/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2`.
- Recording: `npusim record -s Ascend950 -n 0`; kept logs are the three veccore0 files per run (appendix of `~/workspace/skills-library/analyze/st-analysis/spine.md`).
- Split logs. Files over 50 MB are stored as 40 MB `split -d` parts to keep the folder transfer-friendly. Seven logs are split: `runs/simd-live-r64c128g16-t64/logs/instr.bin` (6 parts), the two veccore0 dumps in `runs/simd-live-r{64c256g16,r128c128g16,r128c128g128}-t64/logs/` (2 parts each). Before any tool reads one, rejoin in place: `cat <log>.part-* > <log>` (e.g. `cat runs/simd-live-r64c128g16-t64/logs/instr.bin.part-* > runs/simd-live-r64c128g16-t64/logs/instr.bin`), and re-split the same way after regenerating a chart. Every part set was md5-verified against the original before the original was removed.
- Breakdown (Tables 3, 5, 7): pairing of `logs/instr.bin` by PC and ID inside the VF window; busy = union of `[issue, completion]` merged across warps.
- Figures 1–2: `tools/instr-ipc-plot.py runs/simt-warp_reduce3-r64c128g16-t1024/logs/instr.bin plots/simt-warp_reduce3-t1024-{instr,warp}.png --mode {instr,warp} --pipes RVEC --pipe-panel RVECEX --omit S2R,MOVI,LOP3,ISETP_I,SHFI,MOV,LEA,IADD_X,IADD,END,IMAD_I,PLOP3 [--origin first for instr]`.
- Figure 4 (ratio grid): `plot_ratio_grid.py` renders `plots/ratio-grid.{png,svg,html}` from `ratio-grid.json` (hand-built SVG in the SV3 style, rasterized with CairoSVG; no browser needed on aarch64).
- Figure 3: `tools/instr-ipc-plot.py runs/simd-live-r64c128g16-t64/logs/instr.bin plots/simd-base-instr.png --mode instr --kind simd --pipes RVEC --pipe-panel RVECEX --origin first --omit SZEROEXT,SSHLI,SSUB,SMAX,SADD,SMIN,PLT,VLOOP,SMEM_BAR,SEND,SNOP,SMOVI,VDUPS,SMOVK,PSET`.
- Sources that were not kept: the discarded SIMT rungs and the G=64 probe live in `sv8_case3_bcast.py` and the exploration sections of the theoretical files.