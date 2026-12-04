# ReBusters 2nd release notes

## 0.1.4

- **Most controllers work now, not only Xbox pads:** PlayStation (DualShock 4, DualSense and older), Switch Pro
  and Joy-Cons, 8BitDo pads, arcade sticks and generic USB pads. The game reads them through SDL and its
  community list of thousands of controllers, so their buttons land in the right places. A pad that isn't on
  the list becomes a controller the first time you press one of its buttons; set it up on the Controls page.
- **Buttons are named as on your pad:** Cross, Circle, Square and Triangle (in their colours), L1 / R2 and
  Options on a PlayStation pad; B, A, ZL, ZR, − and + on a Switch pad. The menu shows each controller by its
  name. On a Switch pad, A (the right button) chooses in the menu and B goes back, as on the Switch.
- The ready-made layouts go by position, so fire, reload and bomb sit in the same place on every pad. Your
  saved controls stay as they were.
- **Enhanced graphics on weaker PCs (Steam Deck, older laptops):** a new **Low** quality (Display page) draws
  the 3D at the arcade's own resolution without edge smoothing, and **Auto** now really steps down by itself
  (less edge smoothing, then a lower resolution) when your graphics card can't keep full speed. Enhanced mode
  also no longer draws the 3D a second time, the old way, in the background. The log notes the speed every
  10 seconds, to help with reports of a slow game.
- **Choosing a graphics card takes effect straight away** (Display page, for PCs with more than one), instead
  of after restarting the game. If the chosen card can't be used, the game stays on the one before and says so.

Same install as before: download `ReBusters2nd-Setup.zip`, run `Setup.exe` and install into the same folder.
Your settings, controls and save memory are kept. Setup puts two new files next to the game, `SDL2.dll` and
`gamecontrollerdb.txt`.

> Not yet tried with real PlayStation, Switch or other non-Xbox pads (none were at hand). Reports are welcome.

## 0.1.3

- **The game window has its own icon:** the title bar, the taskbar and Alt+Tab now show the game's icon (made
  from your own copy of the title screen when you install) instead of Windows' plain default.

Same install as before: download `ReBusters2nd-Setup.zip`, run `Setup.exe` and install into the same folder.
Your settings, controls and save memory are kept.

## 0.1.2

- **The gun sounds right:** the real cabinet has a small speaker inside each gun, which plays a loud buzz
  for as long as the trigger is held. It was mixed into your speakers at full volume, almost drowning the
  bang. It is now quiet by default: menu, Audio, **Gun speaker**: Off, Quiet or Full. The reload click and
  the continue countdown come from the same speaker, so Quiet keeps them.
- **Bullets hitting zombies sound as on the arcade:** that sound (and a few other effects) was played two or
  three times over, a fraction of a millisecond apart, which made it hollow and boomy. It now plays once,
  matching recordings of a real machine.
- Leaving the arcade's operator menu (EXIT) restarts the game, as the real board does, instead of opening
  the menu again.

Same install as before: download `ReBusters2nd-Setup.zip`, run `Setup.exe` and install into the same folder.
Your settings, controls and save memory are kept.

## 0.1.1

- **The mouse works in the pause menu:** point at a row to choose it, click to change it (the ‹ › arrows step
  a value back and forth), click a page's name to go to it; the wheel moves up and down the list and right
  click goes back. Whatever the pointer is over lights up softly, so it's clear what a click will do.
- **The project page says up front how to open the menu:** Tab or Esc, or Back + Start on a controller.
- **Choose your mouse buttons:** menu, Controls, Show: **Mouse buttons**. Fire, reload, bomb, insert coin and
  Start can each be any mouse button (or none), for mice with fewer buttons or a different preference.
- **CRT screen filter:** Display, Screen filter: **CRT** or **CRT (curved)**: the arcade monitor's soft
  scanlines, its red-green-blue phosphor stripes and a little glow; the curved one bends the picture like the
  tube's glass (mouse and light-gun aim follow the bend).
- The click that closes the menu no longer also fires the gun.
- Known gaps now explain the two unused songs fans have found ("The Strange Visitor" and "Othello") and why
  they are left out: nobody knows where either was meant to go.
- In full screen the pointer now shows while the menu is open.

Same install as before: download `ReBusters2nd-Setup.zip`, run `Setup.exe` and install into the same folder.
Your settings, controls and save memory are kept.

## 0.1.0 (first test release)

<p align="center"><img src="https://raw.githubusercontent.com/QuietClubGames/ReBusters2nd/main/docs/images/stage1.png" alt="Stage 1 with three players" width="720"></p>

ReBusters 2nd is an unofficial PC version of **Beast Busters: Second Nightmare** (SNK / ADK, 1998, Hyper Neo
Geo 64). It does not include the game: you need your own legally obtained copies of the MAME sets
`bbust2.zip` and `hng64.zip`. Setup turns them into a native Windows program on your PC.

**Download:** `ReBusters2nd-Setup.zip` below. Unzip it, run `Setup.exe` and choose your two ROM sets. Setup
isn't code-signed, so Windows may say "Windows protected your PC": choose **More info**, then **Run anyway**.

> [!WARNING]
> **Experimental:** PC light guns, several mice at once, three controllers at once and online play have only
> been tested on one PC with simulated devices and a simulated internet connection, never by real players on
> real hardware. So far the game has been played for real with one mouse. Please report how they work for you.

### What's in it

- **The whole game, running natively:** all six stages, the bosses, the ending, the attract mode, the
  arcade's operator menu and its saved settings and high scores.
- **The mouse is a gun:** left click fires, right click reloads, middle click throws a bomb; the side buttons
  insert a coin and press Start.
- **Up to three players** on mice (one per player), keyboard or Xbox-style controllers. Sticks aim faster the
  further you push them.
- **PC light guns** (Sinden, GUN4IR and the like), with a white-border option for Sinden.
- **A pause menu** (Tab / Esc, or Back + Start): display, audio, controls, game, online and system pages,
  over the game's title screen.
- **The arcade's settings:** players (two- or three-gun cabinet), free play, difficulty, blood and gore,
  language, demo sound, coin and continue prices.
- **Enhanced graphics:** the 3D redrawn at your screen's resolution. F9 switches back to the arcade's picture.
- **Online co-op for two PCs**, with rollback.

<p align="center">
<img src="https://raw.githubusercontent.com/QuietClubGames/ReBusters2nd/main/docs/images/worm.png" alt="The giant worm on the bus" width="350"> <img src="https://raw.githubusercontent.com/QuietClubGames/ReBusters2nd/main/docs/images/chainsaw.png" alt="The chainsaw boss" width="350">
<img src="https://raw.githubusercontent.com/QuietClubGames/ReBusters2nd/main/docs/images/menu.png" alt="The pause menu" width="350"> <img src="https://raw.githubusercontent.com/QuietClubGames/ReBusters2nd/main/docs/images/spider.png" alt="A boss fight" width="350">
</p>

### Two or three players?

The arcade machine came as a two-gun or a three-gun cabinet, and the operator told the game which: **Game →
Players** in the pause menu. New installs start at **Three**. If a third player can't join (for example with
older save data), set it to Three. **Free play** is a separate setting on the same page: with it on, each
player just presses their Start.

### Known gaps

- Not yet compared frame by frame with the arcade board.
- Online play is for two players and connects directly: over the internet the host needs UDP port 7600
  forwarded on their router, or both players use a virtual-LAN tool. No lobby or matchmaking.
- The sound chip's echo effect is not reproduced.
- Setup is not code-signed. Windows only.

If something goes wrong, please open an issue and attach `bbust2.log` from the install folder (the run before
it is `bbust2.old.log`), and `setup.log` if the problem was with installing.

<sub>An unofficial fan project, not affiliated with or endorsed by SNK or ADK. Beast Busters and Hyper Neo Geo
64 are trademarks of their owners.</sub>
