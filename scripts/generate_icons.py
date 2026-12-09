#!/usr/bin/env python3
"""Generate every XIV MIDI Studio icon and installer image from the branding sheet.

Source: scripts/branding/welcome-sheet.png -- eight 163x330 installer welcome images
drawn at 2x, one per colour palette, each with the app icon near the top.

Usage: python3 scripts/generate_icons.py   (needs Pillow)
Outputs:
  run_environment/graphics/appicons/<palette>.png   256 px, one per palette (in-app choice)
  default palette (roles_trim) as:
    run_environment/graphics/{icon,midieditor}.png, manual/midieditor.png,
    midieditor.ico, midieditor.icns, run_environment/midieditor.ico,
    scripts/packaging/windows/{midieditor.png,package.png,midieditor.ico,watermark.png},
    scripts/packaging/debian/{midieditor.png,logo48.png}
"""
from pathlib import Path
from PIL import Image, ImageDraw

ROOT = Path(__file__).resolve().parent.parent
SHEET = ROOT / "scripts" / "branding" / "welcome-sheet.png"
DEFAULT = "roles_trim"
# Palette id -> top-left corner of its 326x660 panel on the sheet.
PANELS = {
    "crystal": (48, 108), "crystal_trim": (394, 108), "roles": (740, 108), "roles_trim": (1086, 108),
    "heavensward": (48, 822), "stormblood": (394, 822), "shadowbringers": (740, 822), "dawntrail": (1086, 822),
}
PANEL_W, PANEL_H = 326, 660
ICON_X, ICON_Y, ICON_SIZE, ICON_RADIUS = 50, 99, 226, 52  # icon box inside a panel, 2x pixels


def rounded_mask(size, radius, k=4):
    m = Image.new("L", (size * k, size * k), 0)
    ImageDraw.Draw(m).rounded_rectangle([0, 0, size * k - 1, size * k - 1], radius * k, fill=255)
    return m.resize((size, size), Image.LANCZOS)


def icon(sheet, pid, size):
    x, y = PANELS[pid]
    crop = sheet.crop((x + ICON_X, y + ICON_Y, x + ICON_X + ICON_SIZE, y + ICON_Y + ICON_SIZE)).convert("RGBA")
    crop.putalpha(rounded_mask(ICON_SIZE, ICON_RADIUS))
    return crop.resize((size, size), Image.LANCZOS)


def welcome(sheet, pid):
    x, y = PANELS[pid]
    return sheet.crop((x, y, x + PANEL_W, y + PANEL_H)).convert("RGB").resize((PANEL_W // 2, PANEL_H // 2), Image.LANCZOS)


def main():
    sheet = Image.open(SHEET).convert("RGB")
    gfx = ROOT / "run_environment" / "graphics"
    win = ROOT / "scripts" / "packaging" / "windows"
    deb = ROOT / "scripts" / "packaging" / "debian"
    for pid in PANELS:
        icon(sheet, pid, 256).save(gfx / "appicons" / f"{pid}.png")
    for p in (gfx / "icon.png", gfx / "midieditor.png", ROOT / "manual" / "midieditor.png"):
        icon(sheet, DEFAULT, 128).save(p)
    sizes = [16, 24, 32, 48, 64, 128, 256]
    for ico in (ROOT / "midieditor.ico", ROOT / "run_environment" / "midieditor.ico", win / "midieditor.ico"):
        icon(sheet, DEFAULT, 256).save(ico, sizes=[(s, s) for s in sizes],
                                        append_images=[icon(sheet, DEFAULT, s) for s in sizes if s != 256])
    icon(sheet, DEFAULT, 512).save(ROOT / "midieditor.icns")
    icon(sheet, DEFAULT, 64).save(win / "midieditor.png")     # installer header logo
    icon(sheet, DEFAULT, 256).save(win / "package.png")       # installer window icon
    welcome(sheet, DEFAULT).save(win / "watermark.png")       # installer welcome image, 163x330
    icon(sheet, DEFAULT, 48).save(deb / "midieditor.png")
    icon(sheet, DEFAULT, 48).save(deb / "logo48.png")
    print("icons written")


if __name__ == "__main__":
    main()
