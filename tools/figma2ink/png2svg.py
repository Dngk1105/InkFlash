#!/usr/bin/env python
"""PNG pixel art 1 bit -> SVG vector để kéo vào Figma (docs/design/figma-setup.md).

Mỗi pixel thành 1 x 1 px. Vector `body` (trắng) phủ cả phần không trong suốt, vector `outline` (đen) nằm trên.
Chỉ nhận pixel đen, trắng và trong suốt; pixel xám hoặc có màu thì báo lỗi.

    python tools/figma2ink/png2svg.py assets/pixel/mascot/*.png -o build-render/svg
"""
import argparse
import glob
import os
import sys

from PIL import Image

CLEAR, WHITE, BLACK = 0, 1, 2


def read_pixels(path):
    image = Image.open(path).convert("RGBA")
    pixels = []
    for y in range(image.height):
        row = []
        for x in range(image.width):
            r, g, b, a = image.getpixel((x, y))
            if a == 0:
                row.append(CLEAR)
            elif a == 255 and (r, g, b) in ((0, 0, 0), (255, 255, 255)):
                row.append(BLACK if r == 0 else WHITE)
            else:
                sys.exit(f"{path}: pixel ({x}, {y}) = {(r, g, b, a)}, chỉ nhận đen, trắng hoặc trong suốt")
        pixels.append(row)
    return image.width, image.height, pixels


def trace(width, height, inside):
    """SVG path of the boundary of all cells where inside(x, y), straight runs merged."""
    def on(x, y):
        return 0 <= x < width and 0 <= y < height and inside(x, y)

    edges = {}
    for y in range(height):
        for x in range(width):
            if not on(x, y):
                continue
            for start, end, covered in (((x, y), (x + 1, y), on(x, y - 1)),
                                        ((x + 1, y), (x + 1, y + 1), on(x + 1, y)),
                                        ((x + 1, y + 1), (x, y + 1), on(x, y + 1)),
                                        ((x, y + 1), (x, y), on(x - 1, y))):
                if not covered:
                    edges.setdefault(start, []).append(end)
    path = ""
    while edges:
        first = current = next(iter(edges))
        points = [first]
        while True:
            following = edges[current].pop()
            if not edges[current]:
                del edges[current]
            current = following
            if current == first:
                break
            points.append(current)
        count = len(points)
        corners = [p for i, p in enumerate(points)
                   if not any(points[i - 1][k] == p[k] == points[(i + 1) % count][k] for k in (0, 1))]
        path += "M" + "L".join(f"{x} {y}" for x, y in corners) + "Z"
    return path


def to_svg(path):
    width, height, pixels = read_pixels(path)
    body = trace(width, height, lambda x, y: pixels[y][x] != CLEAR)
    outline = trace(width, height, lambda x, y: pixels[y][x] == BLACK)
    parts = []
    if any(WHITE in row for row in pixels):
        parts.append(f'<path id="body" fill="#ffffff" fill-rule="evenodd" d="{body}"/>')
    if outline:
        parts.append(f'<path id="outline" fill="#000000" fill-rule="evenodd" d="{outline}"/>')
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
            f'viewBox="0 0 {width} {height}">{"".join(parts)}</svg>')


def main():
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8")
        sys.stderr.reconfigure(encoding="utf-8")
    parser = argparse.ArgumentParser(description="PNG pixel art 1 bit -> SVG cho Figma")
    parser.add_argument("png", nargs="+", help="file PNG, nhận cả mẫu *.png")
    parser.add_argument("-o", "--out", default="build-render/svg", help="thư mục ghi SVG (mặc định build-render/svg)")
    args = parser.parse_args()
    files = [f for pattern in args.png for f in (sorted(glob.glob(pattern)) or [pattern])]
    os.makedirs(args.out, exist_ok=True)
    for path in files:
        name = os.path.splitext(os.path.basename(path))[0] + ".svg"
        svg = to_svg(path)
        with open(os.path.join(args.out, name), "w", encoding="utf-8", newline="\n") as f:
            f.write(svg)
        print(f"{path} → {os.path.join(args.out, name)}")


if __name__ == "__main__":
    main()
