"""SIMT/SIMD ratio chart across G, one line per tile size (N = R*C).

Same raw-SVG style as SV3's plots/ratio_simt_simd.svg (Segoe UI, tinted
winner regions, no chart library). Rasterized with CairoSVG.

  ratio = SIMT VF / SIMD VF
  ratio > 1  -> SIMD finishes in fewer cycles (SIMD better)
  ratio < 1  -> SIMT better
"""
from __future__ import annotations

import json
from pathlib import Path

import cairosvg

CASE = Path(__file__).resolve().parent
data = json.loads((CASE / "ratio-grid.json").read_text())

GS = [16, 32, 64, 128]
SHAPES = ["64x128", "128x128"]  # grouped by N = 8192, 16384
META = {
    "64x128": {"label": "N = 8192  (64 × 128)", "color": "#2E6FAF"},
    "128x128": {"label": "N = 16384  (128 × 128)", "color": "#E4762C"},
}
FONT = "Segoe UI, Roboto, Helvetica, Arial, sans-serif"

W, H = 1360, 760
ML, MR, MT, MB = 150, 60, 100, 110
PW, PH = W - ML - MR, H - MT - MB

Y0, Y1 = 0.8, 4.0  # ratio axis range


def ypix(v: float) -> float:
    return MT + PH * (1 - (v - Y0) / (Y1 - Y0))


def xpix(i: int) -> float:
    # ordinal slots, padded half a slot each side
    slot = PW / len(GS)
    return ML + slot * (i + 0.5)


parts = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" '
         f'viewBox="0 0 {W} {H}" font-family="{FONT}">',
         f'<rect width="{W}" height="{H}" fill="#ffffff"/>']

# winner regions: teal above 1 (SIMD better), orange band below (SIMT better)
parts.append(f'<rect x="{ML}" y="{ypix(Y1)}" width="{PW}" height="{ypix(1.0)-ypix(Y1)}" fill="#3A9188" opacity="0.06"/>')
parts.append(f'<rect x="{ML}" y="{ypix(1.0)}" width="{PW}" height="{ypix(Y0)-ypix(1.0)}" fill="#E8833A" opacity="0.08"/>')

# gridlines + y tick labels
yv = 1.0
while yv <= Y1 + 1e-9:
    y = ypix(yv)
    if abs(yv - 1.0) > 1e-9:
        parts.append(f'<line x1="{ML}" y1="{y:.1f}" x2="{ML+PW}" y2="{y:.1f}" stroke="#E5E7EB" stroke-width="1"/>')
    parts.append(f'<text x="{ML-14}" y="{y+5:.1f}" text-anchor="end" font-size="15" fill="#6B7280">{yv:g}</text>')
    yv += 0.5

# parity line
yp = ypix(1.0)
parts.append(f'<line x1="{ML}" y1="{yp:.1f}" x2="{ML+PW}" y2="{yp:.1f}" stroke="#6B7280" stroke-width="1.5" stroke-dasharray="7 5"/>')

# x axis + tick labels
xaxis = ypix(Y0)
parts.append(f'<line x1="{ML}" y1="{xaxis:.1f}" x2="{ML+PW}" y2="{xaxis:.1f}" stroke="#9CA3AF" stroke-width="1.5"/>')
slot = PW / len(GS)
for i, g in enumerate(GS):
    x = xpix(i)
    parts.append(f'<line x1="{x:.1f}" y1="{xaxis:.1f}" x2="{x:.1f}" y2="{xaxis+8:.1f}" stroke="#9CA3AF" stroke-width="1.5"/>')
    parts.append(f'<text x="{x:.1f}" y="{xaxis+34:.1f}" text-anchor="middle" font-size="16" fill="#374151">G = {g}</text>')

# region captions
parts.append(f'<text x="{ML+PW-16}" y="{ypix(Y1)+30:.1f}" text-anchor="end" font-size="15" font-weight="600" fill="#2F7D6B">SIMD better</text>')
parts.append(f'<text x="{ML+PW-16}" y="{ypix(1.0)+26:.1f}" text-anchor="end" font-size="15" font-weight="600" fill="#B4571F">SIMT better</text>')

# series
slot = PW / len(GS)
for shape in SHAPES:
    m = META[shape]
    pts = []
    for i, g in enumerate(GS):
        cell = data[shape][str(g)]
        ratio = cell["simt"]["vf"] / cell["simd"]["vf"]
        pts.append((xpix(i), ypix(ratio), ratio, cell))
    # smooth-ish polyline (straight segments, monotone data)
    poly = " ".join(f"{x:.1f},{y:.1f}" for x, y, _, _ in pts)
    parts.append(f'<polyline points="{poly}" fill="none" stroke="{m["color"]}" stroke-width="3.5" '
                 f'stroke-linecap="round" stroke-linejoin="round"/>')
    for x, y, ratio, cell in pts:
        parts.append(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="7.5" fill="#ffffff" stroke="{m["color"]}" stroke-width="3"/>')
        parts.append(f'<text x="{x:.1f}" y="{y-16:.1f}" text-anchor="middle" font-size="16" '
                     f'font-weight="700" fill="{m["color"]}">{ratio:.2f}</text>')
        tip = (f'SIMT {cell["simt"]["vf"]} · SIMD {cell["simd"]["vf"]}')
        parts.append(f'<title>{m["label"]}  G={GS[pts.index((x, y, ratio, cell))]}  ratio {ratio:.3f}  ({tip})</title>')

# legend (top right)
lx = ML + PW - 430
ly = 52
for shape in SHAPES:
    m = META[shape]
    parts.append(f'<line x1="{lx}" y1="{ly}" x2="{lx+44}" y2="{ly}" stroke="{m["color"]}" stroke-width="3.5"/>')
    parts.append(f'<circle cx="{lx+22}" cy="{ly}" r="6.5" fill="#ffffff" stroke="{m["color"]}" stroke-width="2.6"/>')
    parts.append(f'<text x="{lx+56}" y="{ly+6}" font-size="16" fill="#111827">{m["label"]}</text>')
    ly += 34

# title
parts.append(f'<text x="{ML}" y="46" font-size="22" font-weight="700" fill="#111827">'
             f'SIMT / SIMD cycle ratio across the group width</text>')
parts.append('</svg>')

svg = "\n".join(parts)
out_svg = CASE / "plots" / "ratio-grid.svg"
out_png = CASE / "plots" / "ratio-grid.png"
out_html = CASE / "plots" / "ratio-grid.html"
out_svg.write_text(svg)
cairosvg.svg2png(bytestring=svg.encode(), write_to=str(out_png), scale=1.6)
# html wrapper with inline svg for hover titles
out_html.write_text(
    "<!doctype html><meta charset='utf-8'><title>SV8 SIMT/SIMD ratio</title>"
    f"<div style='max-width:1360px;margin:24px auto'>\n{svg}\n</div>"
)
print("->", out_png)
print("->", out_svg)
print("->", out_html)
