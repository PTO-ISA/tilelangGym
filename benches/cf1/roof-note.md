# Roof — CF1 kept schedules (N = 2048, K = 8)

Working note; the table lives in `ANALYSIS.md` §4.
Kept: SIMT **Opmatch t256** (VF 620); SIMD **KEEP l64** (VF 624).
N = 256 roofs are archived in `exploration.md`.

## SIMT roof (t256)

Unique movement: load 8192 B + 32 B thr = 8224 B; store 8192 B;
results 2048 selects.

### Best-line at the best thread

| pipe | work | line (t256) | cycles |
| --- | --- | --- | --- |
| load (LDS.b32) | 8224 B | 76.38 B/cyc | 107.7 |
| store (STS) | 8192 B | 92.30 B/cyc | 88.8 |
| op (SEL; FSETP feeds it) | 2048 el | 26.01 el/cyc | 78.7 |

```text
roof = max(107.7, 88.8, 78.7) = 107.7 cyc   (load-bound at t256)
```

Measured 620 → **5.8×**.

### Saturation-line variant

| pipe | work | line | cycles |
| --- | --- | --- | --- |
| load | 8224 B | 97.72 B/cyc @1024t | 84.2 |
| store | 8192 B | 99.60 B/cyc @1024t | 82.2 |
| op | 2048 el | 26.01 el/cyc @256t | 78.7 |

```text
saturation roof = 84.2 cyc
measured 620 → 7.4×
```

At t256 the two roofs are close: the launch has the warps. Remaining gap
is fused k-loop cadence.

## SIMD roof (lanes 64)

Term form (unique issues): VLD 25 + VST 25 + VCMP 262 + VSEL 262 + VDUPS
14 = **588 cyc** serial; overlap **262 cyc**.

Measured 624 → **1.06× serial**, 2.38× overlap.

Capacity-form compare (2048 cyc-scale) is the misbuilt roof at this
length; the term form is the one the §4 table would carry if SIMD sat
in §4. SIMD numbers live in §3; the SIMT roof is the §4 table.
