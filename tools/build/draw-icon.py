"""Render the original Adhan Media icon as a 512-pixel RGB PNG."""
import math
from pathlib import Path
import struct
import sys
import zlib

SIZE = 512
SCALE = 2
WIDTH = SIZE * SCALE


def span(row, left, right, color):
    start = max(0, math.ceil(left * SCALE - 0.5))
    end = min(WIDTH, math.ceil(right * SCALE - 0.5))
    if end > start:
        row[3 * start:3 * end] = bytes(color) * (end - start)


def polygon(row, y, points, color):
    hits = []
    for (x1, y1), (x2, y2) in zip(points, points[1:] + points[:1]):
        if min(y1, y2) <= y < max(y1, y2):
            hits.append(x1 + (y - y1) * (x2 - x1) / (y2 - y1))
    hits.sort()
    for left, right in zip(hits[::2], hits[1::2]):
        span(row, left, right, color)


def disk(row, y, cx, cy, radius, color):
    width_squared = radius**2 - (y - cy)**2
    if width_squared > 0:
        width = math.sqrt(width_squared)
        span(row, cx - width, cx + width, color)


def scanline(y):
    sky_top, sky_bottom = (13, 31, 57), (64, 117, 118)
    sky = bytes(round(top + (bottom - top) * y / SIZE)
                for top, bottom in zip(sky_top, sky_bottom))
    row = bytearray(sky * WIDTH)
    ink, gold = (12, 37, 48), (255, 204, 128)
    disk(row, y, 169, 230, 104, (94, 130, 125))
    disk(row, y, 169, 230, 80, gold)
    polygon(row, y, [(0, 395), (90, 375), (198, 388), (295, 370),
                     (410, 381), (512, 359), (512, 512), (0, 512)], ink)
    disk(row, y, 185, 347, 65, ink)
    polygon(row, y, [(102, 348), (268, 348), (268, 418), (102, 418)], ink)
    polygon(row, y, [(298, 402), (307, 214), (352, 214), (362, 402)], ink)
    polygon(row, y, [(291, 204), (367, 204), (359, 221), (300, 221)], ink)
    polygon(row, y, [(308, 204), (308, 169), (329, 122), (351, 169), (351, 204)], ink)
    polygon(row, y, [(325, 130), (325, 106), (329, 97), (333, 106), (333, 130)], gold)
    polygon(row, y, [(323, 198), (323, 179), (330, 169), (337, 179), (337, 198)], gold)
    polygon(row, y, [(173, 402), (173, 374), (185, 360), (197, 374), (197, 402)], gold)
    return row


def chunk(kind, data):
    return (struct.pack(">I", len(data)) + kind + data
            + struct.pack(">I", zlib.crc32(kind + data)))


def main():
    pixels = bytearray()
    for y in range(0, WIDTH, SCALE):
        top, bottom = (scanline((y + shift + 0.5) / SCALE) for shift in range(SCALE))
        pixels.append(0)
        for offset in range(0, len(top), 6):
            for col in range(3):
                i = offset + col
                pixels.append((top[i] + top[i + 3] + bottom[i] + bottom[i + 3] + 2) // 4)
    png = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", SIZE, SIZE, 8, 2, 0, 0, 0))
    png += chunk(b"IDAT", zlib.compress(pixels, 9)) + chunk(b"IEND", b"")
    Path(sys.argv[1]).write_bytes(png)


if __name__ == "__main__":
    main()
