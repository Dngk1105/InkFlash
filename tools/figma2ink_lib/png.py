# Design: docs/design/figma-to-code.md
"""1 bit images: rows of packed bytes, 1 = white, leftmost pixel in the most significant bit (the K1 frame format)."""
import struct
import zlib

CHANNELS = {0: 1, 2: 3, 4: 2, 6: 4}


def write(path, width, rows):
    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))

    raw = b"".join(b"\x00" + bytes(row) for row in rows)
    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, len(rows), 1, 0, 0, 0, 0))
                + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))


def unfilter(kind, line, previous, bpp):
    for i in range(len(line)):
        a = line[i - bpp] if i >= bpp else 0
        b, c = previous[i], previous[i - bpp] if i >= bpp else 0
        if kind == 1:
            line[i] = (line[i] + a) & 0xFF
        elif kind == 2:
            line[i] = (line[i] + b) & 0xFF
        elif kind == 3:
            line[i] = (line[i] + (a + b) // 2) & 0xFF
        elif kind == 4:
            pa, pb, pc = abs(b - c), abs(a - c), abs(a + b - 2 * c)
            line[i] = (line[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 0xFF


def read(data):
    """(width, rows) of a 1 bit gray PNG or an 8 bit PNG without palette; 8 bit pixels below 50 % on white are black."""
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("không phải PNG")
    position, packed, header = 8, b"", None
    while position < len(data):
        length, kind = struct.unpack(">I4s", data[position:position + 8])
        body = data[position + 8:position + 8 + length]
        if kind == b"IHDR":
            header = struct.unpack(">IIBBBBB", body)
        elif kind == b"IDAT":
            packed += body
        position += 12 + length
    width, height, depth, color, _, _, interlace = header
    channels = CHANNELS.get(color)
    if channels is None or interlace or depth not in (1, 8) or (depth == 1 and color != 0):
        raise ValueError("PNG phải 1 bit xám hoặc 8 bit không palette, không interlace")
    raw, stride = zlib.decompress(packed), (width * channels * depth + 7) // 8
    rows, previous = [], bytearray(stride)
    for y in range(height):
        start = y * (stride + 1)
        line = bytearray(raw[start + 1:start + 1 + stride])
        if raw[start]:
            unfilter(raw[start], line, previous, channels if depth == 8 else 1)
        previous = line
        rows.append(bytes(line) if depth == 1 else pack(line, width, channels))
    return width, rows


def pack(line, width, channels):
    bits = 0
    for x in range(width):
        pixel = line[x * channels:x * channels + channels]
        alpha = pixel[-1] if channels in (2, 4) else 255
        gray = pixel[0] if channels < 3 else (pixel[0] + pixel[1] + pixel[2]) // 3
        bits = bits << 1 | (gray * alpha + 255 * (255 - alpha) >= 128 * 255)
    padding = -width % 8
    return (bits << padding).to_bytes((width + padding) // 8, "big")


def difference(rows, others):
    """(differing pixels, rows of the difference: 0 = differs). Images must have the same size."""
    marks = [bytes(~(a ^ b) & 0xFF for a, b in zip(row, other)) for row, other in zip(rows, others)]
    return sum((~b & 0xFF).bit_count() for row in marks for b in row), marks


def ink_change(before, after):
    """(pixels that turned black, pixels that turned white)."""
    added = sum((a & ~b & 0xFF).bit_count() for old, new in zip(before, after) for a, b in zip(old, new))
    erased = sum((b & ~a & 0xFF).bit_count() for old, new in zip(before, after) for a, b in zip(old, new))
    return added, erased
