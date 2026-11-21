"""Drive the arcade's operator Test menu headless, for mapping where its settings are kept.

  testmenu.py <name> <steps> [--base file]

Presses Test at frame 1500 (the main menu is up by frame 1700). <steps> is a string of presses, one every
40 frames from frame 1700: b = BOMB (the menu's "cursor next"), t = TRIGGER (enter / change), w = wait 40
frames. Each press is held 20 frames (the menu ignores shorter ones). Saves a picture after every step to
recomp/frames_tm_<name>/step_NN.png and the save memory to recomp/tm_<name>.nvram, and prints the settings
bytes (save memory 0x2000-0x20FF) that differ from the base file (default recomp/tm_base.nvram, made by a
plain 1600-frame boot with --nvram tm_base.nvram). Changes are written to the save memory only when the
operator leaves the menus, so end the steps with the presses that reach EXIT.

The save file holds the board's 32-bit words in order, so save byte N of the game's view is file byte N.
"""
import os, shutil, subprocess, sys

root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
recomp = os.path.join(root, 'recomp')
args = sys.argv[1:]
base = os.path.join(recomp, 'tm_base.nvram')
if '--base' in args:
    i = args.index('--base')
    base = args[i + 1]
    del args[i:i + 2]
name, steps = args[0], args[1] if len(args) > 1 else ''

script = ['1500=test', '1520=']
t = 1700
dumps = [t - 2]
for s in steps:
    if s == 'b':
        script += ['%d=p1b3' % t, '%d=' % (t + 20)]
    elif s == 't':
        script += ['%d=p1b1' % t, '%d=' % (t + 20)]
    t += 40
    dumps.append(t - 2)
frames = t + 200          # time for the save after leaving the menus
dumps.append(frames - 1)

out = os.path.join(recomp, 'frames_tm_' + name)
if os.path.isdir(out):
    shutil.rmtree(out)
os.makedirs(out)
nv = os.path.join(recomp, 'tm_%s.nvram' % name)
shutil.copyfile(base, nv)
cmd = [os.path.join(recomp, 'bbust2.exe'), '--headless', '--no-sound', '--frames', str(frames), '--nvram', nv,
       '--dump-dir', out, '--dump-frames', ','.join(str(d) for d in dumps), '--input-script', ';'.join(script)]
subprocess.run(cmd, cwd=recomp, stderr=subprocess.DEVNULL, stdout=subprocess.DEVNULL, timeout=300)
bmp2png = os.path.join(root, 'tools', 'bmp2png.py')
for k, d in enumerate(dumps):
    bmp = os.path.join(out, 'frame_%05d.bmp' % d)
    if os.path.exists(bmp):
        subprocess.run([sys.executable, '-I', bmp2png, os.path.join(out, 'step_%02d.png' % k), bmp, '--crop', '0,0,512,340'],
                       stdout=subprocess.DEVNULL)
        os.remove(bmp)
a, b = open(base, 'rb').read(), open(nv, 'rb').read()
diff = [(i, a[i], b[i]) for i in range(0x2000, 0x2100) if a[i] != b[i]]
print('%s: %d steps, settings bytes changed:' % (name, len(steps)), ' '.join('%04X:%02X>%02X' % d for d in diff) or 'none')
