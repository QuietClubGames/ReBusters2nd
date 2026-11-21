"""The pictures Setup makes on the player's PC from their own ROMs (nothing here holds any artwork).

The new game is run once, headless, with BBUST2_TITLE_ART set: it plays from power on to the title screen and
saves it, without the layer of text along the bottom, as a 512x448 BMP (recomp/runtime/video.cpp, "Menu art").
That picture becomes the pause menu's backdrop (menu_art.bmp next to the game), and a square cut of it round
the logo becomes the game's icon. Plain Python only: Setup's trimmed Python has no imaging library.

    rom_art.py <title.bmp> <out.ico>      (for trying it by hand)
"""
import struct
import sys
import zlib

ICON_SIZES = (256, 48, 32, 24, 16)
# The logo's square on the 512x448 title picture: the logo spans about x 40-445, y 50-300; the square round it
# (420 wide, from the top) keeps all of it, with the title's background above and below.
LOGO_SQUARE = (30, 0, 420)     # x, y, size


def read_bmp(path):
    """(width, height, rows of (r, g, b) tuples, top row first) of a 24- or 32-bit BMP."""
    d = open(path, "rb").read()
    if d[:2] != b"BM":
        raise ValueError("not a BMP")
    off = struct.unpack_from("<I", d, 10)[0]
    w, h = struct.unpack_from("<ii", d, 18)
    bpp = struct.unpack_from("<H", d, 28)[0]
    if bpp not in (24, 32):
        raise ValueError("BMP is %d-bit" % bpp)
    step = bpp // 8
    stride = (w * step + 3) & ~3
    rows = []
    for y in range(abs(h)):
        src = y if h < 0 else abs(h) - 1 - y
        base = off + src * stride
        rows.append([(d[base + x * step + 2], d[base + x * step + 1], d[base + x * step]) for x in range(w)])
    return w, abs(h), rows


def crop(rows, x, y, w, h):
    return [r[x:x + w] for r in rows[y:y + h]]


def resize(rows, n):
    """Square picture -> n x n, averaging the source pixels under each new one (good for shrinking)."""
    src = len(rows)
    out = []
    for oy in range(n):
        y0, y1 = oy * src // n, max(oy * src // n + 1, (oy + 1) * src // n)
        line = []
        for ox in range(n):
            x0, x1 = ox * src // n, max(ox * src // n + 1, (ox + 1) * src // n)
            r = g = b = 0
            for yy in range(y0, y1):
                row = rows[yy]
                for xx in range(x0, x1):
                    p = row[xx]
                    r += p[0]; g += p[1]; b += p[2]
            c = (y1 - y0) * (x1 - x0)
            line.append((r // c, g // c, b // c))
        out.append(line)
    return out


def png_bytes(rows):
    """An RGBA PNG of the picture, with its corners rounded off (the icon's shape)."""
    n = len(rows)
    rad = max(2, n * 3 // 16)
    raw = bytearray()
    for y, row in enumerate(rows):
        raw.append(0)
        for x, (r, g, b) in enumerate(row):
            a = 255
            cx = rad - x if x < rad else x - (n - 1 - rad) if x > n - 1 - rad else 0
            cy = rad - y if y < rad else y - (n - 1 - rad) if y > n - 1 - rad else 0
            if cx > 0 and cy > 0:
                dist = (cx * cx + cy * cy) ** 0.5
                a = 0 if dist > rad + 0.5 else 255 if dist < rad - 0.5 else int(255 * (rad + 0.5 - dist))
            raw += bytes((r, g, b, a))

    def chunk(t, data):
        return struct.pack(">I", len(data)) + t + data + struct.pack(">I", zlib.crc32(t + data) & 0xFFFFFFFF)
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", n, n, 8, 6, 0, 0, 0)) +
            chunk(b"IDAT", zlib.compress(bytes(raw), 9)) + chunk(b"IEND", b""))


def write_ico(pictures, path):
    """pictures: {size: PNG bytes}. Windows Vista and later read PNG images inside an .ico."""
    sizes = sorted(pictures, reverse=True)
    head = struct.pack("<HHH", 0, 1, len(sizes))
    off = 6 + 16 * len(sizes)
    entries, data = b"", b""
    for s in sizes:
        png = pictures[s]
        entries += struct.pack("<BBBBHHII", s % 256, s % 256, 0, 0, 1, 32, len(png), off + len(data))
        data += png
    with open(path, "wb") as f:
        f.write(head + entries + data)


def icon_from_title(title_bmp, ico_path):
    w, h, rows = read_bmp(title_bmp)
    if (w, h) != (512, 448):
        raise ValueError("the title picture is %dx%d" % (w, h))
    x, y, s = LOGO_SQUARE
    square = crop(rows, x, y, s, s)
    # shrink in steps (each a whole-number-ish factor) so small sizes stay clean
    big = resize(square, 256)
    pictures = {256: png_bytes(big)}
    for n in ICON_SIZES[1:]:
        pictures[n] = png_bytes(resize(big, n))
    write_ico(pictures, ico_path)


if __name__ == "__main__":
    icon_from_title(sys.argv[1], sys.argv[2])
    print("wrote", sys.argv[2])
