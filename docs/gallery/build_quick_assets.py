"""Build immutable still-image textures and compact search/recipe shards.
Requires Pillow. Run from any directory; inputs are the checked-in atlas and catalog.
No GIFs, videos, network access, or external services are needed.
"""
import json
from pathlib import Path
from PIL import Image
HERE = Path(__file__).resolve().parent
CATALOG = json.loads((HERE / "catalog.json").read_text())
assert len(CATALOG) == 630 and [s["number"] for s in CATALOG] == list(range(1, 631))
(HERE / "thumbs").mkdir(exist_ok=True)
(HERE / "recipes").mkdir(exist_ok=True)
texture = Image.new("RGB", (21 * 64, 30 * 36))
for base in range(1, 631, 90):
    im = Image.open(HERE.parent / "atlas" / f"{base:03d}-{base+89:03d}.webp")
    sheet = Image.new("RGB", (6 * 192, 15 * 108))
    for i in range(90):
        n = base + i
        x, y = 27 + i % 6 * 234, 113 + i // 6 * 192
        tile = im.crop((x, y, x + 218, y + 122))
        sheet.paste(tile.resize((192, 108), Image.Resampling.LANCZOS), (i % 6 * 192, i // 6 * 108))
        texture.paste(tile.resize((64, 36), Image.Resampling.LANCZOS), ((n - 1) % 21 * 64, (n - 1) // 21 * 36))
    sheet.save(HERE / "thumbs" / f"{base:03d}-{base+89:03d}.webp", quality=65, method=6)
# Match the two-stage encoding used to make the initial atlas.
from io import BytesIO
temp = BytesIO()
texture.save(temp, format="WEBP", quality=74, method=6)
temp.seek(0)
Image.open(temp).resize((21 * 48, 30 * 27), Image.Resampling.LANCZOS).save(HERE / "quick-atlas.webp", quality=67, method=6)
rows = []
for s in CATALOG:
    r = s["recipe"]
    rows.append([s["number"], s["style"], r["family"], s["id"], s["title"], r["mood"], r["camera"], r["movement"], r["light"], r["scale"], s["collection"], " ".join(r["tags"]), s["description"]])
def write(path, data):
    path.write_text(json.dumps(data, ensure_ascii=False, separators=(",", ":")), encoding="utf-8")
write(HERE / "quick-index.json", rows)
for i in range(0, len(CATALOG), 30):
    write(HERE / "recipes" / f"{i+1:03d}.json", CATALOG[i:i+30])
