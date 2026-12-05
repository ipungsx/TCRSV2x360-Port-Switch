#!/usr/bin/env python3
"""Homebrew Menu icon from YOUR disc: the title image of default.xex (XDBF image 0x8000, 64x64),
enlarged to 256x256 with the game's name under it. Written to rsv2/assets/icon.jpg (gitignored).

    make_icon.py <image_82000000.bin> [out.jpg]
"""

import os
import struct
import sys
from io import BytesIO
from PIL import Image, ImageDraw, ImageFilter, ImageFont

IMAGE_BASE = 0x82000000
RESOURCE = (0x83960000, 0x5BDDE)  # "55530807" resource of default.xex (XEX header 0x000002FF)


def find_font(size):
    for f in (
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf",
        "/Library/Fonts/Arial Bold.ttf",
        "C:/Windows/Fonts/arialbd.ttf",
    ):
        if os.path.exists(f):
            return ImageFont.truetype(f, size)
    return ImageFont.load_default()


def main():
    if len(sys.argv) < 2:
        sys.exit("usage: make_icon.py <image_82000000.bin> [out.jpg]")
    src = sys.argv[1]
    out = sys.argv[2] if len(sys.argv) > 2 else os.path.join(os.path.dirname(__file__), "..", "assets", "icon.jpg")
    img = open(src, "rb").read()
    o = RESOURCE[0] - IMAGE_BASE
    d = img[o : o + RESOURCE[1]]
    if d[:4] != b"XDBF":
        sys.exit("no XDBF resource where default.xex keeps it")
    _, _, tbl_len, tbl_num, free_len, _ = struct.unpack_from(">4sIIIII", d, 0)
    data = 24 + tbl_len * 18 + free_len * 8
    png = None
    for i in range(tbl_num):
        ns, eid, off, ln = struct.unpack_from(">HQII", d, 24 + i * 18)
        if ns == 2 and eid == 0x8000:
            png = d[data + off : data + off + ln]
            break
    if not png:
        sys.exit("no title image (XDBF image 0x8000)")

    face = Image.open(BytesIO(png)).convert("RGB")
    S = 256
    canvas = Image.new("RGB", (S, S), (10, 10, 12))
    big = face.resize((S, S), Image.LANCZOS).filter(ImageFilter.UnsharpMask(radius=2, percent=60, threshold=2))
    canvas.paste(big, (0, 0))

    band = Image.new("L", (S, S), 0)
    ImageDraw.Draw(band).rectangle([0, 192, S, S], fill=205)
    canvas.paste(Image.new("RGB", (S, S), (8, 8, 10)), (0, 0), band)
    draw = ImageDraw.Draw(canvas)
    draw.rectangle([0, 190, S, 192], fill=(200, 36, 36))
    draw.text((S // 2, 214), "RAINBOW SIX", font=find_font(27), fill=(235, 235, 235), anchor="mm")
    draw.text((S // 2, 240), "VEGAS 2", font=find_font(17), fill=(220, 60, 45), anchor="mm")

    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    canvas.save(out, quality=92)
    print("wrote", out)


if __name__ == "__main__":
    main()
