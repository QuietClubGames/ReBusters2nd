"""Write an input script in which three players play the whole game by themselves (with free play on).

  autoplay.py <out.txt> [--until FRAME] [--seed N] [--players N]

Every 4 frames each player's sight moves along its own sweeping path over the screen while the trigger is
tapped (rapid fire); the pump is pulled every 64 frames, a bomb thrown now and then, and Start pressed every
4 seconds so that a player who died joins again (free play, save memory byte 0x2021 = 1). Run it with
--input-script @out.txt; the run is the same every time, so the headless renderer's pictures and the enhanced
renderer's screenshots (--shot-every) of the same frames can be compared.
"""
import math, random, sys

args = sys.argv[1:]
out = args[0]
until = int(args[args.index('--until') + 1]) if '--until' in args else 60000
seed = int(args[args.index('--seed') + 1]) if '--seed' in args else 5
players = int(args[args.index('--players') + 1]) if '--players' in args else 3
rng = random.Random(seed)

steps = []
for f in range(2600, until, 4):
    held = []
    for p in range(players):
        n = 'p%d' % (p + 1)
        t = f / 59.43
        # sweeping paths (different speeds per player) with a little noise, over the play area
        x = 256 + 200 * math.sin(t * (0.9 + 0.37 * p) + p * 2.1) + rng.uniform(-20, 20)
        y = 190 + 120 * math.sin(t * (1.3 + 0.23 * p) + p * 1.3) + rng.uniform(-15, 15)
        held += ['%spx:%d' % (n, x), '%spy:%d' % (n, y)]
        if (f // 4) % 2 == 0:
            held.append(n + 'b1')
        if (f - 32 * p) % 64 < 8:
            held.append(n + 'b2')
        if (f + 300 * p) % 1800 < 8:
            held.append(n + 'b3')
        if (f + 80 * p) % 240 < 12:
            held.append(n + 'start')
    steps.append('%d=%s' % (f, ','.join(held)))
open(out, 'w').write(';'.join(steps))
print('%d steps to frame %d' % (len(steps), until))
