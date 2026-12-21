# ReBusters 2nd release notes

## 0.1.14

Setup and the size on disk. The game itself plays exactly as before.

- **An "Apps & features entry" box in Setup**, next to the two shortcut boxes. Untick it and Setup writes
  nothing to the Windows registry, so ReBusters 2nd doesn't appear in Windows' list of installed apps. To
  uninstall it then, run `Uninstall.exe` in the game folder (it is always there now). (`Setup.exe /noregister`
  starts with the box unticked.)
- **The game reads its ROMs straight from your zips:** Setup keeps a copy of `bbust2.zip` and `hng64.zip` in the
  install's `roms` folder instead of unpacking them, so the installed game takes about 41 MB instead of 116 MB.
  Updating an older install removes the unpacked files.
- Uninstalling also removes the controller files (`SDL2.dll`, `gamecontrollerdb.txt`).

Same install as before: download `ReBusters2nd-Setup.zip`, run `Setup.exe` and install into the same folder.
Your settings, controls, save memory and save states are kept.

## 0.1.13

- **Global VR Analog Guns: the gun's own recoil and ammo display.** These mounted guns are recognised by
  themselves and ReBusters 2nd drives them directly, no other program needed: a kick on every shot, and the
  two-digit display shows the bullets (99 when full, 00 when not playing). Nothing kicks during the attract demo.
  Each can be turned off per player (Controls > Mounted guns: Gun's own recoil, Gun's ammo display). Their
  buttons are set for them: trigger 1, bomb 2, pump 3.
- **Mounted guns are remembered by the device itself**, so they stay with their player when other devices are
  plugged in or out; a gun that isn't plugged in is never replaced by another device.
- **Windows calibration is used**: guns calibrated in Windows' game controller settings line up straight away.
- **Steady aim** (Off, Light, Medium, Strong): small movements of the gun are ignored so the sight doesn't shake.
- Thanks to **Brad-D** for supplying the fix: his mounted-gun build is where these came from.

*Experimental: tested with a pretend gun, not yet a real Global VR gun.*

Same install as before: download `ReBusters2nd-Setup.zip`, run `Setup.exe` and install into the same folder.
Your settings, controls, save memory and save states are kept.

## 0.1.12

- **Mounted guns** (issue 7), for arcade cabinets whose guns are fixed to the cabinet and wired to a board that
  Windows sees as a game controller (an Ultimarc encoder, an Arduino, a modified USB pad board): **Controls >
  Show: Mounted guns**. For each player: Gun type *Mounted gun*, which device, which two axes (boards can carry
  two or three guns), Reverse X / Y for guns wired the other way round, a live reading of the gun, Calibrate (aim
  at the top-left and bottom-right corners), and which button is trigger, pump, bomb, coin and Start. The sight
  goes exactly where the gun points. Mice, light guns and controllers are unchanged. *(Experimental: tested with
  a pretend gun, not yet a real one.)*
- **No recoil during the attract demo:** with Light-gun outputs on, guns no longer kick or rumble while the game
  plays its demo by itself. The ammo still counts on guns with a display, and recoil works as before in a game.

Same install as before: download `ReBusters2nd-Setup.zip`, run `Setup.exe` and install into the same folder.
Your settings, controls, save memory and save states are kept.

## 0.1.11

- **Sounds no longer cut off when the screen gets busy** (issue 1). The game sets up spare sound-chip voices for
  each hit and expects them to run out and come free again; here they never did, so voices stayed taken and the
  game cut off sounds that were still playing to make room. Fixed: in a long three-player test, hit sounds cut
  off while still loud fell from 1,100 to 244, and every hit now plays (before, 177 never did). The overall sound
  is a little fuller, as more sounds play to the end.

Same install as before: download `ReBusters2nd-Setup.zip`, run `Setup.exe` and install into the same folder.
Your settings, controls, save memory and save states are kept.

## 0.1.10

- **Coin + Start opens the menu**, for arcade cabinets whose controls send only the game keys (no Esc or Tab):
  press a player's Insert coin and Start keys together. Works for all three players. A coin on its own still
  counts, now when you let go of the key; no credit is added and no player joins when Coin + Start is used.

Same install as before: download `ReBusters2nd-Setup.zip`, run `Setup.exe` and install into the same folder.
Your settings, controls, save memory and save states are kept.

## 0.1.9

- **Sound > Every hit plays** (on): in busy moments the arcade's own sound program skips some bullet-hit
  sounds, about 1 in 20 at the worst. ReBusters 2nd now plays those itself, a moment late. Turn it off to
  hear exactly what the arcade does.
- **Cheats** on the System page, off unless you turn them on: infinite life, infinite bombs, infinite
  credits. They don't work in online play.
- **System > Game buttons in the menu** (on): for arcade cabinets, the keys and buttons you set for playing
  also work the menu. Aim moves, the trigger chooses, the pump goes back, the bomb changes tab. The usual menu
  keys and buttons still work.
- **Start and Insert coin on other keyboard layouts** (issue 6): the default keys are now the ones in the
  1, 2, 3 and 5, 6, 7 places on any keyboard (on a French keyboard, &, é, " and so on), and the Controls page
  shows keys as your keyboard prints them. Keys you already set are kept; **Restore defaults** on the Controls
  page picks up the new ones.

Same install as before: download `ReBusters2nd-Setup.zip`, run `Setup.exe` and install into the same folder.
Your settings, controls, save memory and save states are kept.

## 0.1.8

- **Separate volumes for music and sound effects** (Sound page: Music, Effects), as asked for in issue 1. The
  gun speaker is now a slider too (50% is the usual level, 100% the old Full).
- **Picture > Sides:** what fills the space beside the picture on a wide screen: Black, a blurred copy of the
  picture, or your own bezel art (put a `bezel.png` in the game folder).
- **Controls > Show crosshairs:** turn the game's aiming sights off, for real light guns.
- **Controls > Light-gun outputs** (off unless you turn it on): recoil, damage, ammo and life for all three
  players, sent to Hook of the Reaper the way MAME does, so guns with recoil kick on every shot. *(Experimental.)*
- Thanks to jackiebrown098 (issue 4) for the light-gun outputs, bezel and crosshair work.

Same install as before: download `ReBusters2nd-Setup.zip`, run `Setup.exe` and install into the same folder.
Your settings, controls, save memory and save states are kept.

## 0.1.7

- **A new menu look, Tabs, is now the default.** The sections are tabs along a purple band across the top:
  LB / RB (Q / E) change tab, up / down choose a setting, left / right change it, B (Esc) goes back to the
  game, and the mouse clicks the tabs. The screen filter's preview card is twice the size, and the logo sits
  faint behind the settings.
- Updating starts you on Tabs once, whatever you had before. The earlier menus are still there in
  **System > Menu style**: Two steps (sections down the left, A to go in) and Quick.

Same install as before: download `ReBusters2nd-Setup.zip`, run `Setup.exe` and install into the same folder.
Your settings, controls, save memory and save states are kept.

## 0.1.6

- **Saving over a filled slot no longer asks.** On the Save states page, X (F5) saves into the chosen slot
  straight away, even if it already holds a save. Deleting (Y / Delete) still asks for a second press. Quick
  save was already instant and is unchanged.
- Controller buttons checked after a report that B both bombs and reloads: on the Standard layout B is only
  the bomb, and X or RB reloads; the game is never sent a reload when B is pressed.

Same install as before: download `ReBusters2nd-Setup.zip`, run `Setup.exe` and install into the same folder.
Your settings, controls, save memory and save states are kept.

## 0.1.5

0.1.4 was never published on its own, so its changes (below) come with this one: most controllers,
Enhanced mode on weaker PCs, graphics card switching at once.

- **Save states: 8 slots with pictures.** Save the game at any moment and come back to it, even after quitting.
  A new **Save states** page in the menu shows each slot with a picture of the moment and the date: Enter (A) loads,
  F5 (X) saves, Delete (Y) deletes. While playing: **F5** quick save, **F8** quick load, **F6 / F7** choose the
  slot, **F4** undoes a load you didn't mean (press it again to go back), **F1** opens the Save states page. On a
  controller, hold **Back** (View, Share, −) with RB, LB, D-pad left / right, LT or Y. Back on its own still
  puts in a coin when you let go.
- All of these keys and buttons can be changed: Controls page, **Show: Save states**. Pads without a Back
  button can use Start or a stick click instead.
- **A new pause menu:** the sections down the left on a purple strip with the Beast Busters logo, the settings
  on the right, and what the buttons do along the bottom. It works in two steps: choose a section (its
  settings show dimmed), press A or Enter to go in, B or Esc to come back. **System > Menu style: Quick** keeps
  the old way. Display is now called Picture, Audio is Sound, and Game is System.
- **The mouse works throughout the menu** (on from the start, **System > Menu mouse** turns it off): click a
  section, a setting or any of the hints along the bottom; right click goes back.
- **Quit** opens a small box: back to the game, restart the game, or quit to the desktop.
- **Screen filter preview:** while choosing a filter, a card shows the paused game close up through it.
- **Peek:** hold Y (P on the keyboard, or the middle mouse button) and the menu fades away so you can see the
  paused game full size with your settings; let go and the menu is back.
- **Sound in the background** (on / off) and **Sound output** (choose the speakers or headphones by name) on the
  Sound page, and **Pause in the background** (off unless you turn it on) on the System page.
- Save states are off during online play. They are kept in a `saves` folder next to the game; after an update,
  older save states show as "Older version" and can't be loaded.

Same install as before: download `ReBusters2nd-Setup.zip`, run `Setup.exe` and install into the same folder.
Your settings, controls and save memory are kept. Setup puts two new files next to the game, `SDL2.dll` and
`gamecontrollerdb.txt`, and the new menu takes the game's logo from your own ROMs. Save states go in a new
`saves` folder.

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
