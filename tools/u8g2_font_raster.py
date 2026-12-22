# Design: docs/design/ui.md
"""Sinh font cho ink_ui từ một font có đường cong (TTF, OTF): FreeType vẽ từng glyph 1 bit ở đúng cỡ pixel.

  python tools/u8g2_font_raster.py Andika-Regular.ttf sans_16 --size 16 --ipa
  python tools/u8g2_font_raster.py CharisSIL-Regular.ttf serif_72 --size 72 --chars 0123456789

Các bước:
  1. Vẽ mỗi glyph ở cỡ --size bằng Pillow, chế độ 1 bit, có hinting của font.
  2. Ghi BDF rồi chạy bdfconv, dùng chung hàm với tools/u8g2_font_ttf.py (font pixel nét thẳng).
  3. Giải mã lại mảng U8g2 và so từng pixel với glyph đã vẽ; lệch thì báo lỗi.

Cần Pillow và fontTools. Giấy phép font ghi trong third_party/fonts/<font>/; OFL có tên giữ riêng thì <name> không dùng
tên đó (Andika, Charis: đặt sans_*, serif_*).
"""
import argparse
import os
import re
import sys

from fontTools.ttLib import TTFont
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from u8g2_font_ttf import BDFCONV, OUT_DIR, RANGES, bdf_from_entries, write_font  # noqa: E402

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "figma2ink"))
from make_u8g2_ttf import c_bytes, decode_font, font_source  # noqa: E402

# English IPA signs outside RANGES: eng, secondary stress, theta. Only for fonts that print IPA: eng makes the serif
# fonts one pixel taller.
IPA_RANGES = [(0x14B, 0x14B), (0x2CC, 0x2CC), (0x3B8, 0x3B8)]


def glyph_entry(font, code, size):
    """(code point, advance, (rows, x offset, y of the bottom row) or None when empty), as u8g2_font_ttf.raster()."""
    origin = 2 * size
    image = Image.new("1", (4 * size, 4 * size), 0)
    draw = ImageDraw.Draw(image)
    draw.fontmode = "1"
    draw.text((origin, origin), chr(code), font=font, fill=1, anchor="ls")
    advance = round(font.getlength(chr(code), mode="1"))
    box = image.getbbox()
    if box is None:
        return code, advance, None
    x0, y0, x1, y1 = box
    if x0 == 0 or y0 == 0 or x1 == image.width or y1 == image.height:
        sys.exit(f"u8g2_font_raster.py: glyph U+{code:04X} lớn hơn vùng vẽ")
    pixels = image.load()
    rows = [[1 if pixels[x, y] else 0 for x in range(x0, x1)] for y in range(y0, y1)]
    return code, advance, (rows, x0 - origin, origin - y1)


def verify(path, entries):
    """Decode the generated array and compare every glyph with its raster."""
    size, lines = font_source(path)
    data = c_bytes(lines)
    if len(data) not in (size, size - 1):
        sys.exit(f"u8g2_font_raster.py: đọc được {len(data)} byte, mảng khai báo {size}")
    _, glyphs = decode_font(data)
    bad = []
    for code, advance, raster in entries:
        glyph = glyphs.get(code)
        if glyph is None or glyph[3] != advance:
            bad.append(code)
        elif raster and (glyph[2], glyph[0], glyph[1]) != raster:
            bad.append(code)
    if bad:
        sys.exit(f"u8g2_font_raster.py: {len(bad)} glyph lệch sau bdfconv: " + " ".join(f"U+{c:04X}" for c in bad[:10]))


def main():
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    parser = argparse.ArgumentParser(description="Sinh font ink_ui từ font có đường cong")
    parser.add_argument("ttf", help="file TTF hoặc OTF, không phải font variable")
    parser.add_argument("name", help="tên ngắn, chữ thường và gạch dưới; biến sinh ra là ink_ui_font_<name>")
    parser.add_argument("--size", type=int, required=True, help="cỡ chữ, pixel một em")
    parser.add_argument("--chars", help="chỉ lấy các ký tự này (mặc định: RANGES trong u8g2_font_ttf.py)")
    parser.add_argument("--ipa", action="store_true", help="thêm ŋ, ˌ, θ cho phiên âm tiếng Anh")
    parser.add_argument("--out-dir", default=OUT_DIR, help="thư mục ghi file .c")
    args = parser.parse_args()
    if not re.fullmatch(r"[a-z][a-z0-9_]*", args.name):
        sys.exit("u8g2_font_raster.py: tên ngắn chỉ gồm chữ thường, số, gạch dưới")
    if not os.path.isfile(BDFCONV):
        sys.exit(f"u8g2_font_raster.py: thiếu {BDFCONV}; chạy git submodule update --init")
    source = TTFont(args.ttf)
    if "fvar" in source:
        sys.exit("u8g2_font_raster.py: font variable; tạo bản tĩnh bằng fontTools.varLib.instancer trước")
    cmap = source.getBestCmap()
    ranges = [(ord(c), ord(c)) for c in sorted(set(args.chars))] if args.chars else sorted(RANGES + (IPA_RANGES if args.ipa else []))
    codes = [code for lo, hi in ranges for code in range(lo, hi + 1)]
    missing = [code for code in codes if code not in cmap]
    if missing:
        print(f"Font thiếu {len(missing)} ký tự: " + " ".join(f"U+{c:04X}" for c in missing[:10]))
    font = ImageFont.truetype(args.ttf, args.size)
    entries = [glyph_entry(font, code, args.size) for code in codes if code in cmap]
    text, line_height = bdf_from_entries(entries, args.name, 1, args.size)
    origin = f"tools/u8g2_font_raster.py from {os.path.basename(args.ttf)} (size {args.size})"
    path, _ = write_font(text, args.name, origin, line_height, args.out_dir, ranges)
    verify(path, entries)


if __name__ == "__main__":
    main()
