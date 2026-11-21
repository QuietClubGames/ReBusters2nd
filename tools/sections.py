"""The code sections that get recompiled. Shared by make_symbols.py and the build script.

Each section is a raw big-endian code image loaded at `vram`. Only functions whose entry
falls inside [lo, hi) are recompiled.

The function lists (tools/data/functions_*.txt: start and end address per line) come from Ghidra's
analysis (build_recomp.ps1 -Ghidra). They hold addresses only, no game code, and are kept in the
repository so a build needs neither Ghidra nor Java. They fit Beast Busters: Second Nightmare (set bbust2) and BIOS brom1.bin.
"""
import os
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# Where the code images made from the ROMs are (and the combined ROM goes). The installer's build
# (tools/install/build_from_rom.py) points this at its own scratch folder with BBUST2_WORK.
WORK = os.environ.get('BBUST2_WORK') or os.path.join(ROOT, 'work')

def p(*parts):
    return os.path.join(ROOT, *parts)

def w(name):
    return os.path.join(WORK, name)

# The game's code area inside the RAM image (see tools/build_image.py). 0x80000180 is the exception
# handler (Cause, EPC, eret: done by hand in hw.cpp); 0x80004000-0x80007FFF is the BIOS's service routines
# (recompiled from the BIOS itself, section .bios); the rest below 0x80008000 is empty.
GAME_RANGES = [
    (0x80008000, 0x80089440),   # the game, from its entry point to the last library routine
]

BIOS_SERVICES = {int(l, 16) for l in open(p('tools', 'bios_seeds.txt')) if l.strip() and not l.startswith('#')}
# 9FC08C00 jumps into the middle of code Ghidra puts in other functions, which N64Recomp can't follow.
# Beast Busters 2 has not been seen calling it.
BIOS_SERVICES -= {0x9FC08C00}

SECTIONS = [
    # Main RAM 0x80000000-0x803FFFFF as the BIOS leaves it. Code is only in GAME_RANGES;
    # the rest is data, kept in the image so jump tables can be read.
    dict(name='.text', image=w('bbust2_ram_80000000.bin'), vram=0x80000000,
         funcs=p('tools', 'data', 'functions_game.txt'), extra=p('tools', 'extra_functions.txt'),
         ranges=GAME_RANGES),
    # BIOS service routines: BIOS 0x8000-0xBFFF, recompiled at their original address (0x9FC08000+).
    dict(name='.bios', image=w('bios_9fc00000.bin'), vram=0x9FC00000,
         funcs=p('tools', 'data', 'functions_bios.txt'), extra=None,
         ranges=[(0x9FC08100, 0x9FC0C000)],
         # Beast Busters 2 calls the BIOS services through a dispatcher (func_800158B0: service = the
         # table at 0x80004000), so every entry of that table is included (tools/bios_seeds.txt), not only
         # the four the fighting games use. Any other address is named at run time ("indirect call to ...").
         only=BIOS_SERVICES),
]

COMBINED_ROM = w('recomp_rom.bin')
