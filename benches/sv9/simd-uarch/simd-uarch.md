# SV9 SIMD single-opcode rates

One opcode family per launch, hand-written CCE (`pure-burst-sv9.asc`),
recorded with `npusim record`. Busy is the union of the target opcode's
`[issue, completion]` windows, both ticks included. Runs: `simd-uarch/runs/`.

**Status after the 2026-12-11 audit:** the VMAX/VMIN/VCMAX/VCMIN cells are
clean and stand. The **VSEL cell is void** (see §"Correction record"); the
working VSEL line comes from the S2 kernel window instead. Issue counts in
the first publication also double-counted start+completion rows — all
counts below are start rows only.

The registry (`cce/techniques/simd-op-bursts.md`) holds VLD / VSTI / VCVT /
VADD / VMUL / VMULA; the rows below cover the SV9 selection-tree opcodes it
does not hold. Full vector length fp32 VL=64 (256 B per vector register), no
thread sweep. NVEC = vector issues in the band.

## Correction record (2026-12-11)

- **VSEL `vsel-n32` void.** The burst window held the whole preload/store
  plumbing: 192 `SMEM_BAR`, 74 `VSTI`, 74 `SMOVI`, 54 `PSTI`/`PLDI` inside
  a 1284-tick window — the compare/select band was throttled by the store
  drain (steady-state spacing 11 ticks, a store cadence, not the select
  pipe). On top, the published "64 issues" counted start+completion rows;
  the trace holds **32 VSEL issues** (one per NVEC vector), so even the
  busy÷issues arithmetic was 2× off. All rates from this cell are void;
  the body stays for the negative record.
- **Working VSEL line = the S2 kernel window** (`try-s2-hoist_store-…`):
  60 issues, busy union 120 → **2.0 cyc/issue** with the compare feed in
  context. Quoted as a kernel-in-context line, not a pure band — a pure
  VSEL burst with a drained store has not been climbed; if a later study
  needs it as a registry row, follow `simd-op-bursts.md` "Adding or
  updating a SIMD row".

## RV_VMAX / RV_VCMAX — clean

Band: `vmax(a[i], b)` ×NVEC, then one cross-lane `vcmax` fold.

| cell | issues (starts) | busy | run |
| --- | ---: | ---: | --- |
| n16 | 2 | 7 | `runs/vmax-n16/` |
| n32 | 2 | 7 | `runs/vmax-n32/` |
| n64 | 2 | 7 | `runs/vmax-n64/` |

Elementwise `RV_VMAX`: **7 cycles for the whole band** (2 issues, pipe
folds the strip loop; 65-tick window is preload/store plumbing outside the
busy union). At NVEC=64 that is 4096 elements in 7 cycles ≈ **585 el/cyc**
sustained. `RV_VCMAX`: **17 cycles per fold** at every NVEC — the
cross-lane reduce latency, independent of band width.

## RV_VMIN / RV_VCMIN — clean

Mirror cells of VMAX (min tree over candidate indices):

| cell | issues (starts) | busy | run |
| --- | ---: | ---: | --- |
| n16 | 2 | 7 | `runs/vmin-n16/` |
| n32 | 2 | 7 | `runs/vmin-n32/` |
| n64 | 2 | 7 | `runs/vmin-n64/` |

`RV_VCMIN` fold: **17 cycles**, same as VCMAX. Min and max trees are the
same hardware speed.

## RV_VSEL (with `RV_VCMP_EQ` feed) — cell void, kernel line quoted

| source | issues | busy | per-issue | run |
| --- | ---: | ---: | ---: | --- |
| burst `vsel-n32` | — | — | — | **VOID** (correction record) |
| S2 kernel window | 60 | 120 | **2.0 cyc/issue** | `runs/try-s2-hoist_store-e256-k8-t64-keep/` |

The kernel line is in-context (compare feed + kill usage interleaved); it
is what the theoretical note quotes. A pure drained-preload VSEL burst is
owed if another study needs a registry row.

## Takeaway for the SV9 roof

- Elementwise vector min/max: **7 cycles per folded strip loop** —
  effectively free next to the cross-lane fold.
- The **cross-lane fold (VCMAX/VCMIN) at 17 cycles is the real per-round
  constant** of the SIMD selection tree: K rounds × 2 folds = 34 cycles of
  unavoidable reduce latency per round.
- VCMP/VSEL at ~2–3.3 cyc/issue in context; never quote the void burst
  cell.
