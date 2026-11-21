"""Build the Beast Busters: Second Nightmare program images from the ROM set.

Usage: build_image.py <roms dir> <work dir>

Writes into <work dir>:
  bbust2_program_be.bin     the 16 MB cart program (004-pr01a..04a), big-endian
  bbust2_ram_80000000.bin   main RAM 0x80000000-0x803FFFFF as the BIOS leaves it: this is what gets
                            recompiled (code) and searched for jump tables

How the game gets into RAM (like Buriki One): the BIOS copies 4 MB, cart 0x100000 -> RAM 0x80000000
(header +0x50/+0x54/+0x58), puts its own service routines at 0x80004000 (the game's image already holds
an identical copy) and jumps to header +0x5C = 0x80008000.
"""
import os, struct, sys

roms, work = sys.argv[1], sys.argv[2]


def interleave(lo_path, hi_path):
    a = open(lo_path, 'rb').read()
    b = open(hi_path, 'rb').read()
    il = bytearray(len(a) * 2)
    for i in range(0, len(a), 2):
        il[i * 2:i * 2 + 2] = a[i:i + 2]
        il[i * 2 + 2:i * 2 + 4] = b[i:i + 2]
    n = len(il) // 4
    return struct.pack('>%dI' % n, *struct.unpack('<%dI' % n, il))


d = os.path.join(roms, 'bbust2')
be = interleave(os.path.join(d, '004-pr01a.81'), os.path.join(d, '004-pr02a.82'))
be += interleave(os.path.join(d, '004-pr03a.83'), os.path.join(d, '004-pr04a.84'))
if be[0x60:0x6E] != b'HYPER NEOGEO64' or not be.startswith(b'Beast Busters 2'):
    sys.exit('this does not look like the Beast Busters: Second Nightmare program')
src, dst, words, entry = struct.unpack('>4I', be[0x50:0x60])
if (src, dst, words, entry) != (0x04100000, 0x00000000, 0x00100000, 0x80008000):
    sys.exit('unexpected cart header: %08X %08X %08X %08X' % (src, dst, words, entry))

ram = be[0x100000:0x100000 + words * 4]
os.makedirs(work, exist_ok=True)
open(os.path.join(work, 'bbust2_program_be.bin'), 'wb').write(be)
open(os.path.join(work, 'bbust2_ram_80000000.bin'), 'wb').write(ram)
print('program %d MB; RAM image %d MB (cart 0x100000 -> 0x80000000)' % (len(be) >> 20, len(ram) >> 20))
