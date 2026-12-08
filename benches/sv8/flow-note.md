# SV8 flow note

Study clock starts 2026-12-03 15:23 HKT.

## ask-first

status: ok
clock: answers in at 15:23, study start
cell: live arm, case SV8
run: (none yet)
finding: SIMT and SIMD bodies were given. Baseline arm is live. PTO-DSL is in the study. Hand-written CCE is skipped.
next: name the focus shape, then the SIMT thread sweep

Ask-first answers:

- SIMT backend: Ascend. Checkout `/home/onasismelchiorjeyakumar/workspace/tilelang`. Venv `.venv`. `build/lib/libtilelang.so` already built (27M, Nov 17). Not rebuilt.
- SIMD backend: PTO. Checkout `/home/onasismelchiorjeyakumar/workspace/simd_exploration/tilelang`. Venv `.venv`. `build/lib/libtilelang.so` already built (28M, Dec 3). Not rebuilt.
- PTO-DSL: included. Same PTO venv. `ptoas` is that venv's `bin/ptoas`, added to `PATH` by the harness.
- CANN: `/mnt/fluxdata/Ascend/cann_92b2/cann-9.2.0-beta.2`. A SIMT compile-only smoke booted soc `Ascend950PR_9589` and model `dav_3510`. The harness library path is still `tools/simulator/Ascend950PR_9599/lib`. Which package the study records is open.
- Arms: both SIMT and SIMD given. Baseline is `live`. `spill_dist` stays in the sources.
- Hand-written CCE: skipped.
- Kept logs: the three veccore0 files only.
- Theoretical model: yes. Roof: yes.
- Climb budget: check-ins. After every schedule, stop and report.
- Harness: `harness.py`, `run_one.py`, `record_one.sh` inside this folder. The TileLang files no longer import `common_asc_harness` or `common_pto_harness`.

## harness-smoke

status: fail
clock: about 8 minutes, 15:23 to 15:31
cell: live, R=64, C=128, G=16, SIMT threads 128, SIMD lanes 64
run: compile-only, not a recorded study run
finding: SIMT lowered and compiled. SIMD PTO layout inference rejected the live body (M=64, N=8, L=64, no vectorizable dimension on x_ub).
next: shape trials

## shape

status: ok
clock: chosen at 15:36
cell: focus R=64, C=128, G=16. SIMT threads 128/256/512/1024. SIMD lanes 64/128/256.
run: —
finding: one focus shape
next: SIMD shape trials

## simd-shapes

status: fail
clock: trials at 15:40–15:45
cell: copied SIMT loops, G=16, lanes 64
run: compile-only
finding: the copied loops fail PTO layout on the x_ub index. User asked for a new SIMD baseline.
next: new SIMD body

## simd-baseline

status: ok
clock: check finished 16:01
cell: R=64, C=128, G=16, lanes 64, PTO
run: correctness check, then the scratch tree was removed
finding: packed group axis, reduce_absmax, broadcast multiply. Reference max abs 0. Old SIMD loops and scratch dumps removed. Study arms are SIMT live and this SIMD body.
next: SIMT thread sweep 128/256/512/1024, then the SIMD recorded launch

## simt-sweep

status: ok
clock: 16:15 to 16:26
cell: live, R=64, C=128, G=16, best thread 512, VF 15417
run: runs/simt-live-r64c128g16-t512/logs/
finding: 512 is the shortest VF_SIMT. 256 is 17 cycles longer. 1024 is the longest. SIMD VF is 917. All five launches matched the reference.
next: single-opcode rates

## simt-uarch

status: ok
clock: recorded after the baseline sweep
cell: chart thread 512
run: simt-uarch/runs/<op>-t512/logs/
finding: LDS 60.01 B/cyc, F2F 37.93 el/cyc, FMNMX 11.92, FDIV 17.37, FMUL 21.70, STS 95.81 B/cyc, all at 512. Note is simt-uarch/simt-uarch.md.
next: SIMD single-opcode rates

## simd-uarch

status: ok
clock: after the SIMT uarch note
cell: lanes 64, N=4096 float32, no thread sweep
run: simd-uarch/runs/<op>/logs/
finding: VLD, VST, VABS, and VMUL pop once per cycle. VDIV pops twice every 4 cycles. VMAX comes from reduce_max, one issue every 8 cycles. T.max lowers to VCMP_GT plus VSEL. Note is simd-uarch/simd-uarch.md.
next: theoretical files

## theoretical

status: ok
clock: after both uarch notes
cell: SIMT thread 512, SIMD lanes 64, focus R=64 C=128 G=16
run: runs/simt-live-r64c128g16-t512/logs/ and runs/simd-live-r64c128g16-t64/logs/
finding: SIMT serial sum 2502, Base VF 15417, ratio 6.16. Weakest are STS and LDS. SIMD serial sum 882, overlap bound 273, Base VF 917, ratio 1.04. Weakest are the 8 divides and the floor.
next: climb

## climb-serial

status: ok
clock: one try, then check-in
cell: SIMT serial, R=64 C=128 G=16, thread 512
run: runs/simt-serial-r64c128g16-t512/logs/
finding: VF 12793 versus Base 15417. Kept. Loads halved. Store busy 12228 still dominates.
next: coalesced try

## climb-coalesced

status: ok
clock: one try, then check-in
cell: SIMT coalesced, R=64 C=128 G=16, thread 512
run: runs/simt-coalesced-r64c128g16-t512/logs/
finding: VF 8675 versus Serial 12793. Kept. Source keeps X in vals; the lowered body rematerializes X from UB at the mul. The group abs is read back by the group-start thread as 16 scalar LDS.
next: LDS gap climb

## climb-tree

status: ok
clock: one try, discarded
cell: SIMT tree, thread 512
run: runs/simt-tree-r64c128g16-t512/logs/
finding: VF 9730 versus coalesced 8675. Not kept. Neighbor steps added stores of the running max.
next: check-in

## climb-icache

status: ok
clock: equal-piece split until every piece was clear, then check-in
cell: SIMT icache, thread 512, eight VFs of k=2
run: runs/simt-icache8-r64c128g16-t512/logs/ (8-piece); 2-piece re-record under runs/simt-icache-r64c128g16-t512/
finding: Two VFs of 8 and four VFs of 4 still had all-warp holes. Eight VFs of 2 do not (longest silence 26 cycles). Piece windows 1977 / 1418 / 1410. Eight times either window is 15816 or 11280, both longer than coalesced 8675. Discarded. Later 2-VF chart: sum 10006, BAR inflated 2→10 per piece from compiler-inserted syncs between abs stores.
next: check-in

## uarch-refresh

status: ok
clock: one sweep, same chart thread 512
cell: single-op CCE microbenches at 512
run: simt-uarch/runs/{lds-size,f2f-nobar,fmnmx-v2,fdiv-v2,fmul-v2}-t512/logs/
finding: LDS size-scaled (WPT=96) reaches 96.99 B/cyc at 512; the fixed-N cell was 60.01. F2F without barriers is worse everywhere (512: 17.07 vs 37.93) — the S4 barriers stack the warps into one issue window and stay. FMNMX/FDIV/FMUL Schedule 2 drain the preload before the band and move the sink; busy falls 1375→859, 943→593, 755→396. S1's bands were polluted by load and address traffic, not I-cache: only one ≥40-cycle gap exists in the three S1 traces (FMNMX, 168 cycles, at the checksum).
next: check-in. Theoretical rates updated to the Schedule 2 cells.

## climb-vec-reduce

status: ok
clock: one keep after a refused predicated Ramp try
cell: SIMT vec_reduce, R=64 C=128 G=16, thread 512
run: runs/simt-vec_reduce-r64c128g16-t512/logs/
finding: Coalesced LDS gap was the leader abs walk (4096 of 4864 issues, predicated 1–2 lanes/warp). Predicated `T.Ramp` into float4 scalarized to four scalar loads. Remap: every thread owns one group (`n_groups==threads`) and loads `alloc_local float32x4` via Ramp — lowers to `*(__ubuf__ float4*)` (SV5). instr.bin VF 6986 versus coalesced 9058 (−23%). LDS issues 4864→928, LDS busy 7946→6405, FMNMX busy 4178→560. Max abs 0. Kept. Working body is now vec_reduce.
next: pack X loads

## climb-pack-x

status: ok
clock: one try on top of vec_reduce
cell: SIMT pack_x, R=64 C=128 G=16, thread 512
run: runs/simt-pack_x-r64c128g16-t512/logs/
finding: X load as float16x2 Ramp → `*(__ubuf__ uint1*)` + `__half22float2` (128 B/warp). instr.bin VF 6928 versus vec_reduce 6986 (−58, −0.8%). LDS issues 928→416, LDS busy 6405→6279 (almost flat — union still polluted). F2F issues 768→384. Max abs 0. Kept as a small rung; LDS busy is still ~91% of VF.
next: LDS wall (not FDIV)

## climb-pack-x2

status: discard
clock: one try after pack_x
cell: SIMT pack_x2, thread 512
run: runs/simt-pack_x2-r64c128g16-t512/logs/
finding: Source dedupes inv per half2. Compiler already CSE'd pack_x's duplicate inv0/inv1 — FDIV_I stayed 128/598, LDS 416/6279, VF 6923 (~flat). Not kept.
next: producer-side reciprocal

## climb-pack-inv

status: discard
clock: one try
cell: SIMT pack_inv, thread 512
run: runs/simt-pack_inv-r64c128g16-t512/logs/
finding: Store `1/max(m,eps)` into scale_ub. FDIV_I 128→16, busy 598→286. VF 7074 versus pack_x 6929 (+145). LDS still 416/6303. FDIV is not on the critical path; LDS union still owns ~89% of VF.
next: drop scale LDS via group-local mul

## climb-pack-own

status: discard
clock: one try
cell: SIMT pack_own, thread 512
run: runs/simt-pack_own-r64c128g16-t512/logs/
finding: Inv stays in register; mul reloads group-contiguous float16x4 (`uint2`). VF 16912. LDS busy 16018 (act_med 363), STS busy 12830. Group-strided UB is poison. Not kept.
next: diagnose pack_x LDS by PC

## lds-diagnose

status: ok
clock: after pack_own
cell: pack_x instr.bin LDS act by PC
run: runs/simt-pack_x-r64c128g16-t512/logs/instr.bin
finding: X packed LDS act ~28–52; scale LDS act ~28–83; group-strided float4 abs reload act 363–891 and fills +960..+5200 of the VF. That reload — not FDIV (8.6% busy) — is the LDS wall. FDIV rate looks bad only because its short band sits under the LDS union.
next: pack abs STS to shrink fill pollution

## climb-pack-abs

status: discard
clock: one try
cell: SIMT pack_abs, thread 512
run: runs/simt-pack_abs-r64c128g16-t512/logs/
finding: Abs store as `*(__ubuf__ float2*)`. STS issues 528→400. STS busy flat (3505). VF 7086. Float4 reload still act_max 891. Not kept.
next: docs clean-up

## docs-clean

status: ok
clock: after pack_abs discard
cell: study notes
run: —
finding: Working body is Pack X (VF 6929). Theory + exploration rewritten: tables numbered; "Line" / "Case/line" → Theoretical / Effective/Theoretical; ladder Base→Serial→Coalesced→Vec reduce→Pack X; discarded FDIV/LDS tries summarized in §5. `Analysis.baseline.md` points at Pack X. Source docstring lists kept vs discarded arms. SIMD theory numbered the same way; SIMD climb still not started.
next: logs / naming / Pack X charts

## logs-clean

status: ok
clock: after docs-clean
cell: study tree
run: —
finding: Pack X Instr+Warp charts under `plots/simt-pack_x-*.png` (theory Figures 5–6). Schedule-2 @512 dirs were never recorded (not a rename) — re-recorded `fmnmx-v2`/`fdiv-v2`/`fmul-v2`-t512; citations valid (busy 860/593/396). Renamed `simd_uarch`→`simd-uarch`, `icache8-…`→`simt-icache8-…`; dropped `npusim2`. Stripped disposable `npusim`/`npusim-bin`. Kept in each `logs/`: the two veccore0 dumps when present, plus `instr.bin` when present (charts/busy need the bin; ask-first triad). Kernel runs mostly have the triad; uarch cells are mostly `instr.bin` only.
next: attack the group-strided float4 abs reload (layout / warp-local reduce)

## climb-warp-reduce

status: ok
clock: one arm, thread sweep, then check-in
cell: SIMT warp_reduce, R=64 C=128 G=16, threads 128/256/512/1024
run: runs/simt-warp_reduce-r64c128g16-t{128,256,512,1024}/logs/ (instr.bin at 512 and 1024)
finding: Half-warp ownership + `T.warp_reduce_max` (`asc_reduce_max` / `SIMT_REDUX`). No abs_ub/scale_ub. Text VF 11341 / 6288 / 3850 / 2857. instr.bin best **t1024 VF 2810** (t512 3819). vs Pack X 6929: −45% at 512, −59% at 1024. LDS act 28–39 (float4 reload gone); LDS busy 3135@512 / 2394@1024. Max abs 0. Kept as working body. (Instr/Warp charts were retired when WR3 replaced this arm as the kept schedule; theory Figures 7–8 now embed the WR3 charts.)
next: check-in. Optional: pack half-warp X load; G=32 when available.

## wrap-g64-map

status: ok
clock: after the G=64 half2 probe
cell: note only; probe not a rung
run: runs/simt-warp_g64-r64c128g64-t1024/logs/ (not in the theory tables)
finding: G=64 is one fp16x2 per lane, full warp, one warp_reduce. G>64 (multiple of 64) is the same plus an in-thread max over the extra pairs. Theory doc §3 "Keep in mind". Charts and ladder left as Warp reduce @1024.
next: stop here

## analysis

status: ok
clock: written 2026-12-08 09:34 (study resumed; scheduling stages closed 2026-12-07)
cell: ANALYSIS.md — kept = SIMT Warp reduce @1024 (VF 2810) + SIMD Base @64 (VF 917)
run: —
finding: ANALYSIS.md written per spine. §2 kept schedules (Warp reduce, SIMD Base). §3 SIMD grid + Base busy-union breakdown (matches simd theory Table 3). §4 Warp reduce sweep + breakdown + best-line roof 432 cyc (convert pipe; REDUX band 2328 = 83% of VF has no line). §5 issue rates 2.73 (SIMT) / 1.81 (SIMD body window) + Figures 1–3. §7 head-to-head 2810 vs 917 = 3.06×, instruction census. Appendix: toolchain + plot commands.
next: user conclusion; optional offers — SIMT_REDUX uarch cell, PTO-DSL run, SIMD climb start

## shape-grid

status: ok
clock: recorded 2026-12-08 09:50–10:12 (8 runs, batched 4+4)
cell: 4 new shapes × {SIMT warp_reduce/warp_g64 @1024, SIMD live @64}: 128×128 G16, 64×256 G16, 64×128 G32, 64×128 G64
run: runs/simt-warp_reduce-r{128c128,64c256}g16-t1024/, runs/simt-warp_reduce-r64c128g32-t1024/, runs/simt-warp_g64-r64c128g64-t1024/ (rerun for logs), runs/simd-live-r{128c128,64c256}g16-t64/, runs/simd-live-r64c128g{32,64}-t64/
finding: All 8 PASS max_abs 0. Scale dim (2× tile): SIMT 2.92→3.17 el/cyc, SIMD 8.93→11.72 — gap widens 3.06×→3.70×. Group dim: G=32 doubles SIMT to 5.97 el/cyc (all lanes live), G=64 4.88; SIMD 9.67/9.25 — gap narrows 3.06×→1.62×→1.90×. Table 8 extended; warp_reduce arm un-gated to G=32 (G=64 stays warp_g64 probe).
next: user conclusion

## shape-grid-sweep

status: ok
clock: recorded 2026-12-08 10:20–10:25 (8 runs, batched 4+4)
cell: new shapes × threads {512, 2048} on simt (1024 already recorded)
run: runs/simt-warp_{reduce,g64}-r{128c128,64c256,64c128}g{16,32,64}-t{512,2048}/
finding: 1024 stays best on 128×128/64×256 G16 (5173) and G32 (1371). 2048 over-subscribes G16 (5484) and G32 (1435). G64 improves marginally at 2048: 1669 vs 1678 (−0.5%) — Table 8 row updated to t2048 VF 1669, ratio 1.89.
next: user conclusion

## g128

status: ok
clock: recorded 2026-12-08 10:26–10:41 (4 runs: simt t512/t1024/t2048, simd)
cell: 64×128 G=128 — simt warp_g64 (extended to two fp16x2 pairs + in-thread max), simd live @64
run: runs/simt-warp_g64-r64c128g128-t{512,1024,2048}/, runs/simd-live-r64c128g128-t64/
finding: All PASS max_abs 0. SIMT sweep 1713/1683/1676 — best t2048 VF 1676 (4.89 el/cyc). SIMD VF 871. Table 8 row: ratio 1.92; group-dim gap 3.06→1.62→1.89→1.92. SIMD VF is U-shaped in G (917/847/884/871): fewer strips cut divides but lengthen the serial t walk — G=32 stays the SIMD sweet spot.
next: user conclusion

## ratio-grid

status: ok
clock: recorded 2026-12-08 15:35–16:25 (12 grid runs + 2 reruns after a user stop)
cell: ratio chart, 2 lines grouped by N (64×128 = 8192; 128×128 as the 16384 representative — 64×256 is bit-identical, dropped per user)
run: runs/simt-warp_reduce-r128c128g32-t1024/, runs/simt-warp_g64-r128c128g{64,128}-t2048/, runs/simt-warp_reduce-r64c256g32-t1024/, runs/simt-warp_g64-r64c256g{64,128}-t2048/ (kept as alternates), runs/simd-live-r128c128g{32,64,128}-t64/, runs/simd-live-r64c256g{32,64,128}-t64/ (kept as alternates)
finding: All PASS max_abs 0. VF extracted into ratio-grid.json (marker VF_SIMT / VF per kept run). First pass used the non-pipelined arm for SIMT (ratio 1.62–3.70); superseded by wr3-grid below. Chart plots/ratio-grid.{png,svg,html} via plot_ratio_grid.py (Altair + vl-convert — kaleido/plotly static export unusable here: snap chromium blocked, no CfT arm64). ANALYSIS.md §7.1 + Table 8b + Figure 4 added.
next: user review

## wr3-grid

status: ok
clock: recorded 2026-12-08 16:55–17:05 (10 runs, one batch)
cell: warp_reduce-family grid cells re-recorded with WR3 per user decision (128×128 & 64×256 G=16 at t512/1024/2048; 64×128 & 128×128 G=32)
run: runs/simt-warp_reduce3-r{128c128,64c256}g16-t{512,1024,2048}/, runs/simt-warp_reduce3-r64c128g32-t{512,1024,2048}/, runs/simt-warp_reduce3-r128c128g32-t1024/
finding: All PASS max_abs 0. WR3 bests: 128×128/64×256 G=16 5173→4827 (−6.7%), 64×128 G=32 1371→1227 (−10.5%); 1024 best on every WR3-swept shape. Ratio grid now 1.45–3.46 (G=32 dip 1.45/1.72); ratio-grid.json, Table 8, Table 8b, Table 10, Figure 4 all updated to WR3. G=64/128 rows stay the warp_g64 probe (no pipelined variant). Stale non-canonical plots deleted.
next: user review

## icache-refill-diagnose

status: ok
clock: 2026-12-08 ~11:00
cell: kept Warp reduce @1024 instr.bin
run: runs/simt-warp_reduce-r64c128g16-t1024/logs/instr.bin
finding: The 51-tick all-warp silence at ticks 2248–2299 proven an I-cache refill — sequential resume at +0x10 (FMNMX_I@0xd968 → IADD_I@0xd978), no branch/barrier at either edge; only ≥40-tick hole in the body. Documented in theory §3 Warp reduce.
next: split test on user request

## climb-warp-reduce2-split

status: discard
clock: 2026-12-08 ~11:15
cell: SIMT warp_reduce2, focus cell, thread 1024 — non-pipelined body cut into 2 equal row pieces (256 groups each, two VF launches)
run: runs/simt-warp_reduce2-r64c128g16-t1024/logs/ (instr.bin via npusim record)
finding: PASS max_abs 0. Pieces 1600 + 1420, both hole-free (refill gone, Warp IPC peak 3.80), but whole body 2×1420 = 2840 > 2810 unsplit — the second VF launch tax beats the 51-tick refill. Chart evidence: the VF-1 piece in `logs/instr.bin` re-plots hole-free like the icache 2-VF charts (`simt-uarch/plots/icache-2vf/`); per-piece charts were not kept. Discarded.
next: attack the post-IADD UB-load latency gap instead

## climb-warp-reduce3-pipeline

status: ok
clock: 2026-12-08 ~11:45
cell: SIMT warp_reduce3 (WR3), focus cell, thread 1024 — software-pipelined: group k+1's UB load issued before group k's REDUX/FDIV/FMUL/STS
run: runs/simt-warp_reduce3-r64c128g16-t1024/logs/ (instr.bin via npusim record)
finding: PASS max_abs 0. VF 2810 → 2577 (−8.3%, 3.18 el/cyc). LDS→next-issue gap median 39 → 11 ticks; REDUX band 2328 → 2204; F2F count 1536 → 1024 (preload fp32 reused for abs/product/store). Kept as the working body; Figures 1–2 in ANALYSIS.md and Figures 7–8 in the theory note regenerated (plots/simt-warp_reduce3-t1024-*.png). ANALYSIS.md and SV8-theoretical-simt.md updated to WR3.
next: drain thinning test on user request

## climb-drain-fixes

status: discard
clock: 2026-12-08 ~11:50–12:00
cell: two tries to shrink the near-end thinning (66-tick staggered drain + exposed last-group tail)
run: (none kept)
finding: (1) Group-count rebalance — receiver pays ~121-t cadence vs sender's ~131-t drain share; earliest finisher's marginal group lands past the last finisher's new end → net longer; arm removed (also had a wrong n_groups guard, never ran). (2) REDUX-ahead modulo schedule (warp_reduce5) — built, PASS, but VF 2899 vs 2577: warp_reduce_max is a warp-collective, hoisting adds live values without overlap; removed. WR3 2577 stays.
next: WR3 promotion to ANALYSIS.md
