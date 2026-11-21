"""Put the headless renderer's frame dumps next to the enhanced renderer's screenshots of the same frames.

  compare_renderers.py <sw dir> <hd dir> <out.png> [first] [last] [--width W] [--cols N]

<sw dir> holds frame_NNNNN.bmp (--dump-dir), <hd dir> shot_NNNNN.bmp (--shot-every / --shot-dir) from runs with
the same input script, so the frames match. Each pair: software picture left, enhanced right, the frame number
above. Needs Pillow.
"""
import glob, os, sys
from PIL import Image, ImageDraw

args = sys.argv[1:]
width = int(args[args.index('--width') + 1]) if '--width' in args else 256
cols = int(args[args.index('--cols') + 1]) if '--cols' in args else 4
args = [a for i, a in enumerate(args) if a not in ('--width', '--cols') and (i == 0 or args[i - 1] not in ('--width', '--cols'))]
sw_dir, hd_dir, out = args[0], args[1], args[2]
lo = int(args[3]) if len(args) > 3 else 0
hi = int(args[4]) if len(args) > 4 else 10 ** 9

pairs = []
for p in sorted(glob.glob(os.path.join(sw_dir, 'frame_*.bmp'))):
    f = int(os.path.basename(p)[6:11])
    q = os.path.join(hd_dir, 'shot_%05d.bmp' % f)
    if lo <= f <= hi and os.path.exists(q):
        pairs.append((f, p, q))
if not pairs:
    sys.exit('no matching frames')
h = width * 448 // 512
cell_w, cell_h = width * 2 + 6, h + 14
rows = (len(pairs) + cols - 1) // cols
img = Image.new('RGB', (cols * (cell_w + 8), rows * cell_h), (40, 40, 40))
d = ImageDraw.Draw(img)
for i, (f, p, q) in enumerate(pairs):
    x, y = (i % cols) * (cell_w + 8), (i // cols) * cell_h
    a = Image.open(p).convert('RGB').resize((width, h), Image.LANCZOS)
    b = Image.open(q).convert('RGB')
    # the shot is the whole window; the picture is its centred 4:3 part
    bw, bh = b.size
    pw = min(bw, bh * 4 // 3)
    ph = pw * 3 // 4
    b = b.crop(((bw - pw) // 2, (bh - ph) // 2, (bw - pw) // 2 + pw, (bh - ph) // 2 + ph)).resize((width, h), Image.LANCZOS)
    img.paste(a, (x, y + 12))
    img.paste(b, (x + width + 6, y + 12))
    d.text((x + 2, y), str(f), fill=(255, 255, 0))
img.save(out)
print('%d pairs -> %s %s' % (len(pairs), out, img.size))
