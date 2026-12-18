# Roof — CF3 kept schedules (E = 2048, K = 8)

Working note; tables live in `ANALYSIS.md` §3–§4.
Kept: SIMT **ReCalc t512** (VF 816); SIMD **RFRES l64** (VF 481).

## SIMT roof (t512)

Unique movement: load 8192 B scores + 32 B victims = 8224 B; store 8192 B;
16384 compares/selects (E×K).

### Best-line at the best thread

| pipe | work | line (t512) | cycles |
| --- | --- | --- | --- |
| load (LDS.b32) | 8224 B | 95.95 B/cyc | 85.7 |
| store (STS) | 8192 B | 95.34 B/cyc | 85.9 |
| op (SEL; ISETP feeds it) | 16384 el | 26.7 el/cyc (study) | 613.6 |

```text
roof = max(85.7, 85.9, 613.6) = 613.6 cyc   (select-bound at t512)
```

Measured 816 → **1.33×**.

### Saturation-line variant

| pipe | work | line | cycles |
| --- | --- | --- | --- |
| load | 8224 B | 97.72 B/cyc @1024t (registry) | 84.2 |
| store | 8192 B | 99.60 B/cyc @1024t | 82.2 |
| op | 16384 el | 35.46 el/cyc ISETP @512 (climbed) | 462.0 |

```text
saturation roof = 462 cyc (ISETP-bound)
measured 816 → 1.77×
```

## SIMD roof (lanes 64)

Term form (ideal issues): VLD 25 + VST 25 + VCMP 262 + VSEL 262 + VDUPS 14
= **588 cyc** serial; overlap **262 cyc**.

Measured RFRES 481 → **1.84× overlap**, **0.82× serial**.
