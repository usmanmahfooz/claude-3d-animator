"""Text assets for the desk film: a monospace glyph atlas and two masks for extruded 3D text.
Usage: python gen_assets.py [--cta "Get the|skill|link on my channel"] [--hero "It's|code."]
Needs Pillow. Finds Consolas/Georgia on Windows, Menlo/Georgia on macOS, DejaVu on Linux."""
import argparse, os
from PIL import Image, ImageDraw, ImageFont, ImageFilter
ap = argparse.ArgumentParser()
ap.add_argument('--cta', default="Get the|skill|link on my channel")
ap.add_argument('--hero', default="It's|code.")
a = ap.parse_args()
def font(names, size):
    roots = ['C:/Windows/Fonts/', '/System/Library/Fonts/', '/System/Library/Fonts/Supplemental/', '/Library/Fonts/',
             '/usr/share/fonts/truetype/dejavu/', '/usr/share/fonts/TTF/', '/usr/share/fonts/dejavu/']
    for n in names:
        for r in roots:
            if os.path.exists(r + n): return ImageFont.truetype(r + n, size)
    raise SystemExit('no font found from ' + ', '.join(names))
MONO = ['consola.ttf', 'Menlo.ttc', 'DejaVuSansMono.ttf']
MONOB = ['consolab.ttf', 'Menlo.ttc', 'DejaVuSansMono-Bold.ttf']
SERIFBI = ['georgiaz.ttf', 'Georgia Bold Italic.ttf', 'DejaVuSerif-BoldItalic.ttf']
# glyph atlas: chars 32..126 in cells of 40x80
cw, ch = 40, 80; f = font(MONO, 64)
A = Image.new('L', (cw * 95, ch), 0); d = ImageDraw.Draw(A)
for i in range(95): d.text((i * cw + cw / 2, ch * .52), chr(32 + i), font=f, fill=255, anchor='mm')
A.save('atlas.pgm')
def mask(lines, out, W, H):
    im = Image.new('L', (W, H), 0); d = ImageDraw.Draw(im)
    for txt, names, size, y in lines: d.text((W / 2, y), txt, font=font(names, size), fill=255, anchor='mm')
    im.filter(ImageFilter.GaussianBlur(2.2)).save(out)
h = a.hero.split('|'); mask([(h[0], SERIFBI, 170, 105), (h[-1], SERIFBI, 170, 265)], 'code3d.pgm', 760, 380)
c = a.cta.split('|'); mask([(c[0], MONOB, 130, 95), (c[1], MONOB, 300, 300), (c[2], MONOB, 104, 505)], 'cta3d.pgm', 1300, 590)
print('wrote atlas.pgm code3d.pgm cta3d.pgm')
