#!/usr/bin/env python3
"""Generate the XIV MIDI Studio "Track Stack" app icon in every format the project ships.

Usage: python3 scripts/generate_icons.py   (needs Pillow)
Outputs: run_environment/graphics/{icon,midieditor}.png, manual/midieditor.png,
         run_environment/graphics/xivmidistudio.svg, midieditor.ico, midieditor.icns,
         run_environment/midieditor.ico, scripts/packaging/windows/{midieditor.png,package.png,midieditor.ico},
         scripts/packaging/debian/{midieditor.png,logo48.png}
"""
from pathlib import Path
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parent.parent
BG, BORDER, LANE, LANE_EDGE = "#1a212c", "#2d3b4f", "#2d3a4e", "#3a475a"
# (colour, dash colour, [(start, end), ...]) -- fractions of the lane width
ROWS = [
    ("#3b8ceb", "#2a68b3", [(0.0, 0.49), (0.52, 1.0)]),
    ("#ffd68a", "#b89455", [(0.145, 1.0)]),
    ("#5dcfa3", "#3f9a77", [(0.0, 0.38), (0.61, 1.0)]),
    ("#f08a6e", "#b3604a", [(0.286, 1.0)]),
]
DASHES = [(0.10, 0.26, 0.62), (0.34, 0.5, 0.40), (0.62, 0.8, 0.22)]  # (x0, x1, y) within region, 0..1
S = 512
X0, X1, ROW_H, GAP = 58, 454, 72, 17
Y0 = (S - (4 * ROW_H + 3 * GAP)) / 2


def geometry():
    """Yield (kind, box, radius, colour) primitives in 512-unit space."""
    yield "rect", (8, 8, S - 8, S - 8), 112, BG, BORDER, 14
    for i, (col, dash, regions) in enumerate(ROWS):
        y = Y0 + i * (ROW_H + GAP)
        yield "rect", (X0, y, X1, y + ROW_H), 14, LANE, LANE_EDGE, 3
        for a, b in regions:
            rx0, rx1 = X0 + a * (X1 - X0), X0 + b * (X1 - X0)
            yield "rect", (rx0, y, rx1, y + ROW_H), 14, col, None, 0
            w = rx1 - rx0
            if w > 120:
                for dx0, dx1, dy in DASHES:
                    yield "dash", (rx0 + dx0 * w, y + 12 + dy * (ROW_H - 30), rx0 + dx1 * w, y + 18 + dy * (ROW_H - 30)), 3, dash, None, 0


def render(size, detail=True):
    k = 8
    px = size * k
    sc = px / S
    img = Image.new("RGBA", (px, px), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    for kind, (x0, y0, x1, y1), r, fill, edge, ew in geometry():
        if kind == "dash" and size < 48:
            continue
        box = [x0 * sc, y0 * sc, x1 * sc, y1 * sc]
        if edge:  # draw border as outer fill + inner fill so alpha stays clean
            d.rounded_rectangle(box, r * sc, fill=edge)
            e = ew * sc
            d.rounded_rectangle([box[0] + e, box[1] + e, box[2] - e, box[3] - e], max(r - ew, 1) * sc, fill=fill)
        else:
            d.rounded_rectangle(box, r * sc, fill=fill)
    return img.resize((size, size), Image.LANCZOS)


def svg():
    out = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {S} {S}" width="{S}" height="{S}">']
    for kind, (x0, y0, x1, y1), r, fill, edge, ew in geometry():
        a = f'x="{x0+ew/2:.1f}" y="{y0+ew/2:.1f}" width="{x1-x0-ew:.1f}" height="{y1-y0-ew:.1f}" rx="{r}" fill="{fill}"'
        if edge:
            a += f' stroke="{edge}" stroke-width="{ew}"'
        out.append(f"  <rect {a}/>")
    out.append("</svg>\n")
    return "\n".join(out)


def main():
    gfx = ROOT / "run_environment" / "graphics"
    big = render(1024)
    for p in (gfx / "icon.png", gfx / "midieditor.png", ROOT / "manual" / "midieditor.png"):
        render(128).save(p)
    (gfx / "xivmidistudio.svg").write_text(svg())
    sizes = [16, 24, 32, 48, 64, 128, 256]
    win = ROOT / "scripts" / "packaging" / "windows"
    deb = ROOT / "scripts" / "packaging" / "debian"
    for ico in (ROOT / "midieditor.ico", ROOT / "run_environment" / "midieditor.ico", win / "midieditor.ico"):
        render(256).save(ico, sizes=[(s, s) for s in sizes],
                         append_images=[render(s) for s in sizes if s != 256])
    big.save(ROOT / "midieditor.icns")
    render(64).save(win / "midieditor.png")      # installer logo
    render(256).save(win / "package.png")        # installer window icon
    render(48).save(deb / "midieditor.png")
    render(48).save(deb / "logo48.png")
    print("icons written")


if __name__ == "__main__":
    main()
