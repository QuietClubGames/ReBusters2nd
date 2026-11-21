"""Open the developers' menu (game mode 1, NOTES.md "Developers' menu") and press through it, headless.

  devmenu.py <name> <steps> [--frames N] [--every N]

The menu is opened at frame 1700 (BBUST2_POKE of the mode word gp + 0x530 = 0x801824C0). Steps, one every 40
frames from frame 1800, each press held 20 frames: b = BOMB, t = TRIGGER, p = PUMP, s = START, u/d/l/r = player
1's direction bits, T / P / B = player 2's trigger, pump, bomb, w = wait. (Found with BBUST2_WATCH on its input word 0x801920C2.)
c = coin 1, C = coin 2, S = service; U / D / X = the unwired input byte IN3's bits 0 / 1 / 4, which is what
the menu moves up, down and chooses with (held 6 frames). Pictures every 40 frames (or --every) go to recomp/frames_dev_<name>/.
"""
import os, shutil, subprocess, sys

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
recomp = os.path.join(root, 'recomp')
args = sys.argv[1:]
def opt(n, d):
    if n in args:
        i = args.index(n); v = int(args[i + 1]); del args[i:i + 2]; return v
    return d
frames = opt('--frames', 0)
every = opt('--every', 40)
name, steps = args[0], args[1] if len(args) > 1 else ''
keys = {'b': 'p1b3', 't': 'p1b1', 'p': 'p1b2', 's': 'p1start', 'u': 'p1up', 'd': 'p1down', 'l': 'p1left', 'r': 'p1right',
        'T': 'p2b1', 'P': 'p2b2', 'B': 'p2b3', 'c': 'coin1', 'C': 'coin2', 'S': 'service',
        'U': 'in3:254', 'D': 'in3:253', 'X': 'in3:239'}
script = []
t = 1800
for c in steps:
    if c in keys:
        script += ['%d=%s' % (t, keys[c]), '%d=' % (t + (6 if c in 'UDX' else 20))]
    t += 40
frames = frames or t + 200
out = os.path.join(recomp, 'frames_dev_' + name)
if os.path.isdir(out):
    shutil.rmtree(out)
os.makedirs(out)
nv = os.path.join(recomp, 'tm_dev.nvram')
shutil.copyfile(os.path.join(recomp, 'tm_bios_us.bin.nvram'), nv)
env = dict(os.environ, BBUST2_POKE='1700-1700:801824C3=01')
cmd = [os.path.join(recomp, 'bbust2.exe'), '--headless', '--no-sound', '--bios', 'bios_us.bin', '--frames', str(frames),
       '--nvram', nv, '--dump-dir', out, '--dump-every', str(every)] + (['--input-script', ';'.join(script)] if script else [])
subprocess.run(cmd, cwd=recomp, env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=900)
print('%s: %d steps, %d frames' % (name, len(steps), frames))
