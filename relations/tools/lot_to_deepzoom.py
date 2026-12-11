#!/usr/bin/env python3
"""lot_to_deepzoom.py <in.lot> <out stem>: split a .lot into what never changes and its run (its layers of class
"run"). The rest, at its last frame, is baked with ThorVG (thorvg-python) and cut into a Deep Zoom image,
<stem>.dzi and <stem>_files/<level>/<column>_<row>.webp, which a large-image viewer such as OpenSeadragon loads a tile
at a time; the run is <stem>.run.lot, the same composition with only those layers, which lotview.js draws over the
tiles each frame. The image is the .lot's size times 2, or times less down to 1 so its longer
side stays within 8192 pixels; tiles are 512 pixels with 1 pixel of overlap, lossless WebP.
"""
import json
import math
import shutil
import sys
from pathlib import Path

import thorvg_python as tvg
from PIL import Image

TILE, OVERLAP = 512, 1


def bake(data, width, height):
    engine = tvg.Engine()
    engine.init(0)
    canvas = tvg.SwCanvas(engine)
    canvas.set_target(width, height)
    animation = tvg.LottieAnimation(engine)
    picture = animation.get_picture()
    if picture.load_data(data, "lottie+json", None, True) != tvg.Result.SUCCESS:
        sys.exit("lot_to_deepzoom.py: ThorVG cannot read the .lot")
    picture.set_size(width, height)
    _, frames = animation.get_total_frame()
    animation.set_frame(frames - 1)
    canvas.add(picture)
    canvas.update()
    canvas.draw(True)
    canvas.sync()
    image = canvas.get_pillow("RGBA").convert("RGB")
    engine.term()
    return image


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: lot_to_deepzoom.py <in.lot> <out stem>")
    lot = json.loads(Path(sys.argv[1]).read_bytes())
    still = dict(lot, layers=[layer for layer in lot["layers"] if layer.get("cl") != "run"])
    run = dict(lot, layers=[layer for layer in lot["layers"] if layer.get("cl") == "run"])
    data = json.dumps(still, separators=(",", ":")).encode()
    scale = max(1.0, min(2.0, 8192 / max(lot["w"], lot["h"])))
    width, height = round(lot["w"] * scale), round(lot["h"] * scale)
    image = bake(data, width, height)
    stem = Path(sys.argv[2])
    files = stem.parent / (stem.name + "_files")
    shutil.rmtree(files, ignore_errors=True)
    top = math.ceil(math.log2(max(width, height)))
    for level in range(top, -1, -1):
        w, h = max(1, math.ceil(width / 2 ** (top - level))), max(1, math.ceil(height / 2 ** (top - level)))
        layer = image if (w, h) == image.size else image.resize((w, h), Image.LANCZOS)
        folder = files / str(level)
        folder.mkdir(parents=True)
        for column in range(math.ceil(w / TILE)):
            for row in range(math.ceil(h / TILE)):
                x0, y0 = max(0, column * TILE - OVERLAP), max(0, row * TILE - OVERLAP)
                x1, y1 = min(w, (column + 1) * TILE + OVERLAP), min(h, (row + 1) * TILE + OVERLAP)
                layer.crop((x0, y0, x1, y1)).save(folder / f"{column}_{row}.webp", lossless=True, method=4)
        image = layer
    Path(str(stem) + ".run.lot").write_text(json.dumps(run, separators=(",", ":")), encoding="utf-8")
    stem.with_suffix(".dzi").write_text(
        f'<?xml version="1.0" encoding="UTF-8"?>\n<Image xmlns="http://schemas.microsoft.com/deepzoom/2008" '
        f'Format="webp" Overlap="{OVERLAP}" TileSize="{TILE}"><Size Width="{width}" Height="{height}"/></Image>\n',
        encoding="utf-8")
    print(f"wrote {stem.with_suffix('.dzi')} ({width}x{height}, {top + 1} levels)", file=sys.stderr)


if __name__ == "__main__":
    main()
