<div align="center">

<img src="docs/images/icon.png" alt="" width="96">

# ReBusters 2nd

**Beast Busters: Second Nightmare, rebuilt for Windows.**<br>
An unofficial PC version of SNK and ADK's 1998 Hyper Neo Geo 64 light-gun shooter.

[![Latest release](https://img.shields.io/github/v/release/QuietClubGames/ReBusters2nd?include_prereleases&label=download&style=for-the-badge&color=e8a33d)](../../releases)
[![Downloads](https://img.shields.io/github/downloads/QuietClubGames/ReBusters2nd/total?style=for-the-badge&color=4c8bf5)](../../releases)
![Windows](https://img.shields.io/badge/Windows-10%20%2F%2011-0078D6?style=for-the-badge&logo=windows&logoColor=white)
[![Licence](https://img.shields.io/badge/licence-MIT%20%2B%20MAME's-6e7781?style=for-the-badge)](LICENSE.md)

**[Download](../../releases)** · [Install](#install) · [How to play](#how-to-play) · [Guns, mice and controllers](#guns-mice-and-controllers) · [The menu](#the-menu) · [Playing online](#playing-online-experimental) · [Troubleshooting](#troubleshooting)

<img src="docs/images/stage1.png" alt="Stage 1 with three players, enhanced graphics" width="820">

</div>

> [!IMPORTANT]
> ReBusters 2nd does **not** include the game. You need your own legally obtained copies of two arcade ROM
> sets, as MAME names them: `bbust2.zip` (Beast Busters: Second Nightmare) and `hng64.zip` (the Hyper Neo
> Geo 64 system ROMs). Setup builds the game from them on your PC. The download contains only ReBusters 2nd's
> own code and the open-source tools it uses.

> [!TIP]
> **The pause menu:** press **Tab** or **Esc** (on a controller, **Back + Start**: Share + Options on a
> PlayStation pad, − and + on a Switch pad; on an arcade cabinet, **Coin + Start**). Inside the menu the mouse
> works too: point at something to choose it, click to change it.

> [!WARNING]
> **This is an early test release.** In automated tests the game plays from power on to the ending with three
> players. **PC light guns, several mice at once, three controllers at once and online play are
> experimental:** they have only been tested on one PC with simulated devices and a simulated internet
> connection, never by real players on real hardware. So far the game has been played for real with one
> mouse. Reports of how the rest works for you are very welcome.

## Contents

- [What ReBusters 2nd adds](#what-rebusters-2nd-adds)
- [The game](#the-game)
- [What you need](#what-you-need)
- [Install](#install), [update](#updating) and [uninstall](#uninstalling)
- [How to play](#how-to-play)
- [Guns, mice and controllers](#guns-mice-and-controllers)
- [Two or three players](#two-or-three-players)
- [The menu](#the-menu)
- [Save states](#save-states)
- [Arcade settings](#arcade-settings)
- [Playing online (experimental)](#playing-online-experimental)
- [Your files](#your-files)
- [Troubleshooting](#troubleshooting)
- [Known gaps](#known-gaps)
- [For developers](#for-developers)
- [About and credits](#about-and-credits)

## What ReBusters 2nd adds

| | |
|---|---|
| **No light gun needed** | The mouse is your gun: point and click to fire, right-click to reload, middle-click for a bomb. |
| **Up to three players** | Each player can have their own mouse, controller or set of keys. With "one mouse per player", each mouse's first click claims the next gun. |
| **PC light guns** | Sinden, GUN4IR and the like point straight at the screen, with a white-border option for Sinden, the sights can be hidden, and guns with recoil can kick on every shot (through Hook of the Reaper). *(Experimental.)* |
| **Mounted guns** | Arcade guns fixed to a cabinet, through an encoder or Arduino board: the sight sits exactly where the gun points, with reversed axes, calibration and up to three guns on one board. *(Experimental.)* |
| **Controllers** | **Most pads work**: Xbox, PlayStation, Switch, 8BitDo, arcade sticks and other USB pads (through SDL), for all three players, with the buttons named as on your pad. The stick aims faster the further you push it, two ready-made layouts, full remapping. |
| **Sharper 3D** | The 3D is redrawn on your graphics card at your screen's resolution. Or keep the original picture (F9 switches). |
| **Your screen, your way** | Window, borderless or exclusive full screen; 4:3, stretched or pixel-perfect scaling; sharp, smooth, scanlines, or the look of an arcade monitor (**CRT**, flat or curved). |
| **Save states** | Eight slots with a picture of each moment. Quick save F5, quick load F8, undo a load with F4; on a controller, hold Back with a bumper. They survive quitting the game. |
| **Arcade settings in a menu** | Free play, a two- or three-gun cabinet, difficulty, blood and gore, language, demo sound, coin prices. |
| **Online co-op (experimental)** | Two players over the internet or a home network, with rollback. See [Playing online](#playing-online-experimental). |
| **Native** | Not an emulator: the arcade code is recompiled into a Windows program. |

<div align="center">
<img src="docs/images/worm.png" alt="The giant worm on the bus" width="400"> <img src="docs/images/spider.png" alt="A boss fight in the hospital" width="400">
<img src="docs/images/biker.png" alt="A biker" width="400"> <img src="docs/images/chainsaw.png" alt="The chainsaw boss" width="400">
</div>

## The game

*Beast Busters: Second Nightmare* is a rail shooter that SNK and ADK released in arcades in 1998 on the
Hyper Neo Geo 64 board, the sequel to SNK's 1989 *Beast Busters*. Up to three players, each with a gun: three marines
are sent into New Port Town, a floating city where a disease has turned people into monsters. Each gun has a
trigger, a pump to reload, and a bomb button. Six stages, a boss at the end of each, and an ending.

## What you need

- 64-bit Windows 10 or 11.
- A graphics card with Direct3D 11.
- Your own `bbust2.zip` and `hng64.zip` (see the note at the top).
- About 600 MB of free disk space while installing. The installed game takes about 41 MB.
- A mouse. Extra mice, game controllers (Xbox, PlayStation, Switch, 8BitDo, arcade sticks and most other USB
  pads) or a PC light gun for more players; the keyboard always works.

## Install

1. Download **`ReBusters2nd-Setup.zip`** from the [latest release](../../releases) and unzip the whole folder
   anywhere.
2. Run **`Setup.exe`**.
3. Choose your `bbust2.zip` and `hng64.zip` and where to install, then press **Install**.

Setup checks the ROMs, builds the game from them on your PC and adds desktop and Start menu shortcuts and an
entry in Windows' **Apps & features** list (untick any of the three boxes for what you don't want). It keeps a
copy of your two zips in the install's `roms` folder and the game reads its ROMs straight from them, so nothing
is unpacked. It takes a minute or two. No administrator rights are needed and nothing is downloaded: everything Setup uses
is in the folder you unzipped, which you can delete afterwards. Setup also makes the pause menu's picture and
the game's icon from your own ROMs, so the download holds none of the game's artwork.

Any MAME version's sets work as long as they are complete: Setup finds the files it needs by checksum,
whatever they are named. `hng64.zip` must include the I/O board file `tmp87ph40an.bin`.

> [!NOTE]
> Setup isn't code-signed, so Windows may show **"Windows protected your PC"**. Choose **More info**, then
> **Run anyway**. If your antivirus blocks `Setup.exe`, that is an automatic guess about new, unsigned
> programs: allow it in the antivirus's history list and run Setup again.

### Updating

Download the new `ReBusters2nd-Setup.zip` and install into the same folder as before. Your settings,
controls and the arcade's saved records are kept.

### Uninstalling

**Windows Settings → Apps → ReBusters 2nd → Uninstall**, or run `Uninstall.exe` in the install folder (the
only way if you unticked **Apps & features entry** in Setup). It asks whether to keep your settings, and removes
only the game's own files.

## How to play

1. Start the game from its shortcut. It boots like the arcade machine, into the story and the title.
2. **Insert a coin**, then press **Start**. With **Free play** on (menu, System page), Start alone is enough.
3. Point at the monsters and shoot. When the gun is empty the game tells you to **reload** (pump): right
   click. A **bomb** (middle click) clears the screen when you're surrounded.

The other players join at any time by pressing their own Start (after a coin, unless free play is on).

## Guns, mice and controllers

### The mouse

| | |
|---|---|
| Fire | Left button |
| Reload (the pump) | Right button |
| Bomb | Middle button |
| Insert coin / Start | Back / forward side buttons |

These are the defaults. To change them, for a mouse with fewer buttons or if you'd rather fire with the right
button: menu, **Controls → Show: Mouse buttons**. Each of fire, reload, bomb, insert coin and Start can be any
mouse button, or none. **Mouse defaults** puts them back.

**One mouse** (the default): the Windows pointer is player 1's gun, wherever it is over the picture.

**One mouse per player** (menu, Controls page, **Mice**): plug in a mouse for each player. Each mouse's first
click claims the next free gun: the first is player 1, the next player 2, then player 3. **Choose mice
again** starts over. While players own mice, the pointer stays inside the game window. **Mouse speed** sets
how far a sight moves per mouse movement.

### PC light guns *(experimental)*

Sinden, GUN4IR and other PC light guns act as mice that point straight at the screen, so they work like the
mouse above. For a **Sinden**, turn on **Display → Light-gun border**: a white frame round the picture,
which the gun needs to find the screen. The picture shrinks to fit inside it, so nothing is covered.

**Hide the sights:** with a real light gun you aim with the gun itself, so the game's coloured aiming sights
can be turned off: **Controls → Show crosshairs**. Only the sights go; aiming works the same.

**Recoil and rumble:** turn on **Controls → Light-gun outputs** and ReBusters 2nd tells
[Hook of the Reaper](https://github.com/Fusion-Lightguns/Hook-Of-The-Reaper) when each player fires, is hurt, and how much
ammo and life they have, the same way MAME does (its "network" outputs, on this PC only, port 8000). Hook of
the Reaper then fires the gun's solenoid or rumble on every shot, tapped or held. It needs a game file for
`bbust2`: download [bbust2.txt](extras/hook_of_the_reaper/bbust2.txt) (also attached to each release) and put
it in Hook of the Reaper's game files folder. It is jackiebrown098's file from
[issue 4](https://github.com/QuietClubGames/ReBusters2nd/issues/4), with player 3 added. The outputs are `MSOP_P1_Recoil`, `MSOP_P1_Damage`, `MSOP_P1_Ammo` and `MSOP_P1_Life`, and the same for
P2 and P3. Leave the setting off if you don't use it. Guns with an **ammo display** show each player's bullets
through the same file. During the attract demo (the game playing itself) the ammo still counts on the displays,
but nothing kicks or rumbles.

### Mounted guns (arcade cabinets) *(experimental)*

The arcade cabinet's guns are fixed to it and tell the game where they point through two potentiometers. On a
PC such a gun is wired to a board that Windows sees as a game controller: an Ultimarc encoder, an Arduino
(Pro Micro and the like), a modified USB pad board. ReBusters 2nd reads the gun's two axes and puts the sight
exactly where it points, the way the cabinet does.

In **Controls → Show: Mounted guns**, for each **Player**:

- **Gun type:** *Mounted gun*. (Mice, light guns and controllers keep working as before for everyone else.)
- **Mounted device:** which game controller is that player's gun (*Mounted gun 1* is the first Windows lists).
  The gun itself is remembered, so it stays that player's when other devices are plugged in or out. If it isn't
  plugged in, no other device is used in its place.
- **Axes:** most boards put the first gun on axes 1 and 2 (X and Y). A board carrying two or three guns puts the
  next ones on 3 and 4, 5 and 6: give each player the same device with their own axes.
- **Reverse X / Reverse Y:** for guns wired the other way round.
- **Reading:** what the gun reports now and which buttons are held: move the gun and press its buttons to see
  which number each one is.
- **Steady aim:** ignores the smallest movements of the gun so the sight doesn't shake (Off, Light, Medium,
  Strong).
- **Calibrate:** the menu closes; aim at the top-left corner of the picture and pull the trigger, then at the
  bottom-right. Not needed if the gun is already calibrated in Windows and reaches every edge: ReBusters 2nd
  reads guns with the calibration saved in Windows' game controller settings (Properties → Settings →
  Calibrate).
- **Mounted: trigger, pump, bomb, insert coin, Start:** which of the board's buttons does each (button 1 fires,
  2 reloads and 3 throws a bomb unless you change them).

A board chosen as a mounted gun is not also used as a controller. Recoil and ammo displays work through
Hook of the Reaper as above.

**Global VR Analog Guns** (USB 04B4 / 6870) are recognised by themselves: their buttons are set for them
(trigger 1, bomb 2, pump 3), and ReBusters 2nd drives the gun's own **recoil** (a kick on every shot) and its
two-digit **ammo display** (99 when full, the bullets left, 00 when not playing) with no other program. Each can be
turned off for each player: **Gun's own recoil** and **Gun's ammo display**. Nothing kicks during the attract demo.
Thanks to **Brad-D** for supplying the fix: his mounted-gun build (shown in the
[YouTube short](https://www.youtube.com/shorts/OJF6ZyvVzGY) linked in
[issue 7](https://github.com/QuietClubGames/ReBusters2nd/issues/7)) is where the mounted-gun ideas and the way to
drive these guns came from.

### Controllers

The first controller connected is player 1, the second player 2, the third player 3. ReBusters 2nd reads
controllers through [SDL](https://www.libsdl.org/) and the community
[SDL_GameControllerDB](https://github.com/mdqinc/SDL_GameControllerDB), so thousands of pads and adapters are
recognised with their buttons in the right places: Xbox, PlayStation (DualShock 4, DualSense and older),
Switch Pro and Joy-Cons, 8BitDo, arcade sticks, generic USB and DirectInput pads. The menu shows each pad by its
own name and its buttons as printed on it: Cross, Circle, L1, R2 on a PlayStation pad; B, A, ZL, ZR on a
Switch pad.

The layouts below go by **position**, written as on an Xbox pad: A is the bottom face button (Cross on a
PlayStation pad, B on a Switch pad), B the right one, X the left one, Y the top one; the bumpers are L1 / R1
(L / R) and the triggers L2 / R2 (ZL / ZR). So the same layout sits under your fingers on every pad.

A pad that isn't in the list still works: it becomes a controller the first time you press one of its buttons
(so keyboards that also present a "gamepad" don't take a player's place), with its buttons 1-4 as A, B, X, Y.
Set it up on the Controls page.

| | Standard (default) | Face buttons |
|---|---|---|
| Aim | Either stick, or the D-pad | Left stick, or the D-pad |
| Fire | Right trigger or A | A |
| Reload | Right bumper or X | B |
| Bomb | Left bumper or B | X |
| Start / insert coin | Start / Back | Start / Back |
| Menu | Back + Start | Back + Start |

The further you push a stick, the faster the sight moves, and held right over it speeds up a little more.
**Stick speed** and the dead zone are on the Controls page.

### Keyboard

| | Player 1 | Player 2 | Player 3 |
|---|---|---|---|
| Aim | Arrow keys | R F D G | I K J L |
| Fire / reload / bomb | Z / X / C | A / S / Q | U / O / P |
| Start / insert coin | 1 / 5 | 2 / 6 | 3 / 7 |
| Menu | Tab or Esc | | |
| Arcade cabinet: menu | Coin + Start (5 + 1) | Coin + Start (6 + 2) | Coin + Start (7 + 3) |

On the keyboard, a coin goes in when the coin key is let go, so it can also be held for **Coin + Start**.

<img src="docs/images/controls.png" alt="The Controls page" width="420" align="right">

### Changing controls

On the menu's Controls page, choose **Player** and the control, and press Enter (A on a controller; Cross on
a PlayStation pad, A on a Switch pad). Press a
controller button to add it (again to take it off; up to three per control), or a key to make it the
keyboard key. Esc closes the box. **Restore defaults** puts all three players back on the original keys and
the Standard scheme.

**Start and Insert coin** are there too: **Show: Cabinet, sticks, starting over**. Keys go by the character
printed on them (the key you press is the key you get, on any keyboard layout), except that the default Start
and coin keys (1-3 and 5-7) go by their place on the top row, so they work even where those keys type
something else.

**The menu with your game controls:** with **System → Game buttons in the menu** on (it is, unless you turn it
off), the menu also answers to each player's own controls: aim moves, the trigger chooses, the pump goes
back, the bomb changes tab. Handy on a cabinet. A key the menu already uses (Q, E, S, the arrows, Enter, Esc)
keeps its menu meaning only.

<br clear="right">

## Two or three players

The arcade machine came as a **two-gun or a three-gun cabinet**, and the operator told the game which. In
ReBusters 2nd that is **System → Players** in the menu. New installs start at **Three**. If a third player can't
join (for example with save data from an older version, or one copied from elsewhere), set it to Three.

**Free play** is a separate setting on the same page: with it on, each player just presses their Start, no
coins needed.

## The menu

<img src="docs/images/menu_tabs.png" alt="The pause menu: the sections as tabs across the top, the Picture page's settings below" width="420" align="right">

Press **Tab** or **Esc** on the keyboard, **Back + Start** on a controller, or **Coin + Start** on an arcade cabinet. The game pauses while the menu
is open. The sections are **tabs** along a purple band across the top; the chosen section's settings are in
the panel below, with the game's logo (taken from your ROMs) faint behind them.

| | Controller | Keyboard | Mouse |
|---|---|---|---|
| Change tab | LB / RB | Q / E | Click the tab (or Q / E at the ends of the band) |
| Choose a setting | D-pad or stick up / down | Up / down | Point at it |
| Change it | Left / right, or A | Left / right, or Enter | Click it (‹ › step a value) |
| Back to the game | B or Start | Esc or Tab | Click RESUME, or right click |

On a PlayStation pad A is Cross, B is Circle and LB / RB are L1 / R1; on a Switch pad they are A, B and L / R.
What each button does right now is always along the bottom of the menu, and with the mouse those hints are
buttons too.

<br clear="right">

<img src="docs/images/hints.png" alt="The hints along the bottom: keyboard, then controller" width="820">

*The hints along the bottom: keyboard above, controller below.*

Hold **Y** (Triangle; **P** on the keyboard, or the middle mouse button) to **peek**: the menu fades away and
the paused game shows full size with the settings as they are now; let go and the menu comes back where it was.

The mouse works in the menu from the start. If you'd rather it didn't (say a light gun moves the pointer),
turn off **System > Menu mouse**.

**Prefer the earlier menus?** They're still there, in **System > Menu style**: **Two steps** (the sections down
the left: choose one, A to go in, B to come back) or **Quick** (the same strip on the left, worked like the tabs).

<img src="docs/images/menu.png" alt="The Picture page, with the screen filter's preview card" width="400"> <img src="docs/images/peek.png" alt="Peek: the menu faded away, the paused game full size" width="400">
<img src="docs/images/sound.png" alt="The Sound page" width="400"> <img src="docs/images/system.png" alt="The System page" width="400">
<img src="docs/images/quit.png" alt="The Quit box" width="400">

*Left to right: choosing a screen filter shows the paused game through it on a big card; holding Y (P) to peek;
the Sound page; the System page; the Quit box.*

| Section | What's there |
|---|---|
| **Resume** | Straight back to the game |
| **Save states** | Eight slots with pictures and dates: Enter (A) load, F5 (X) save here, Delete (Y) delete. Saving over a filled slot replaces it at once; deleting asks for a second press |
| **Picture** | Window / borderless / exclusive full screen, window size, monitor, picture shape (4:3, stretch, whole-number), sides (what fills the screen beside the 4:3 picture: black, a dark blurred copy of the game, or bezel art of your own), enhanced or original graphics, quality, screen filter (sharp, smooth, scanlines, CRT, CRT curved, with a preview card showing the paused game close up through it), frame pacing, graphics card, light-gun border, frame-rate counter |
| **Sound** | Volume, Music and Effects (each against the other, so you can turn the music down under the gunfire), gun speaker (a slider for the sounds the cabinet played from a small speaker inside each gun, such as the buzz while firing and the reload click; 50% is its usual level), every hit plays (on), mute, sound in the background (on / off), sound output (Automatic or any of the PC's speakers, headphones, TVs) |
| **Controls** | Mice (one player, or one per player), mouse speed, show crosshairs, light-gun outputs, mounted guns, controller schemes, keys and buttons for each player, sticks, stick speed, dead zone, restore defaults |
| **System** | The arcade's settings (below), the BIOS region, the arcade's operator menu, pause in the background (off unless you turn it on), Menu style (Tabs, Two steps or Quick), Menu mouse, Game buttons in the menu (on), cheats (infinite life, bombs, credits) |
| **Online** | Experimental. Host a game, join one by address, input delay, this PC's address, leave |
| **Quit** | A small box: back to the game, restart the game, or quit to the desktop |

| Key | Does |
|---|---|
| Alt+Enter or F11 | Window / full screen |
| F9 | Enhanced graphics on / off |
| F2 | The arcade's Test button (operator menu) |
| 9 | The arcade's Service button |

## Save states

<img src="docs/images/saves.png" alt="The Save states page with three slots filled" width="420" align="right">

Save the game at any moment and go back to it later, even after closing the game. There are **8 slots**, each
with a small picture of the moment and the date.

| | Keyboard | Controller |
|---|---|---|
| Quick save (into the chosen slot) | F5 | Back + RB |
| Quick load (from the chosen slot) | F8 | Back + LB |
| Choose the slot | F6 / F7 | Back + D-pad left / right |
| Undo a load (press again to redo) | F4 | Back + LT |
| Open the Save states page | F1 | Back + Y |

On the menu's **Save states** page: **A** (Enter) loads the chosen slot, **X** (F5) saves the paused moment into
it, **Y** (Delete) deletes it; with the mouse, click a slot and then a button along the bottom. Saving over a
filled slot replaces it straight away; deleting asks for a second press. The keys and buttons can be changed on **Controls > Show: Save
states**. Back on its own still puts in a coin when you let go. Save states are off during online play.

<br clear="right">

## Arcade settings

<img src="docs/images/title.png" alt="The title screen" width="400" align="right">

The arcade machine had an operator's menu for the owner of the cabinet. ReBusters 2nd puts its settings on
the pause menu's **System** page and keeps them in the arcade's own save memory, so they agree with the original
menu (still there: System page, or F2). They apply straight away.

- **Players**: a two- or three-gun cabinet (see [above](#two-or-three-players)).
- **Free play**: Start alone begins a game.
- **Difficulty**: Easy, Normal, Hard, Hardest.
- **Blood and gore**: green or red blood, with or without flying body parts. Red with body parts is the most
  there is, and the default here.
- **Language**: English or Japanese.
- **Demo sound**: whether the attract demo plays sound.
- **Coin price** and **continue price** (with free play off).
- **BIOS region**: which of the board's BIOS chips to use (its start-up screens). Applies after a restart.

**Cheats** (System page, all off unless you turn them on, not in online play): **infinite life**, **infinite
bombs** (never fewer than three) and **infinite credits** (for when free play is off). There's no ammo
cheat because the normal gun never runs out.

<br clear="right">

## Playing online (experimental)

**This part is experimental.** It has been tested with two copies of the game on one PC, through simulated
slow and unreliable connections (up to 120 ms and 10% of packets lost), and the two stayed in step every
time. It has not yet been played between two real PCs. It connects the two players' PCs directly: there is
no server, lobby or matchmaking.

Two players, each on their own PC with their own copy. One hosts and is player 1; the other joins and is
player 2. Each plays with their own Player 1 controls: mouse, keys or first controller. (Player 3 isn't
available online yet.)

1. **Host:** open the menu, go to **Online**, choose **Host a game**. The game restarts and shows a waiting
   screen with your address.
2. **Joiner:** on the Online page choose **Address to join**, type the host's address (Enter to start
   typing, Ctrl+V pastes), then **Join a game**.
3. The game starts from power on for both of you, with the host's settings. Free play on the host saves
   putting in coins.

- **Same network:** the joiner types the address the host's waiting screen shows.
- **Over the internet:** the host's router must forward **UDP port 7600** to the host's PC, or both players
  use a virtual-LAN tool such as Tailscale, ZeroTier or Radmin VPN.
- **Windows Firewall** asks the first time you host. Choose Allow.
- **Both players need the same BIOS region**, the same ROM sets and the same version of ReBusters 2nd.
- **Input delay** (Online page, the host's choice): 2 suits most connections. Raise it if the picture often
  jumps.

<details>
<summary><b>How it works, briefly</b></summary>

Both copies run the whole game from power on with the same settings, and send each other only what each
player does: the buttons, and where the gun points. Each plays your own presses a couple of frames late
(the input delay), which is usually enough for the other player's to arrive in time. When they are late,
the game carries on with a guess; if the guess was wrong, it goes back to its saved state from that moment
and replays the frames since, in about a thousandth of a second per frame. That is "rollback". Every second
the two copies compare a fingerprint of the game's memory, to be sure they are still playing the same game.
</details>

## Your files

The game keeps everything in its install folder. It sends nothing over the internet except, in an online
game, your controls to the other player.

| File | What it is |
|---|---|
| `settings.ini` | The pause menu's settings |
| `controls.ini` | Keys, controller buttons and schemes. It can be edited by hand; the comments at its top explain it |
| `nvram.bin` | The arcade's own save memory: operator settings and high scores |
| `saves\` | Your save states (`slot1.state` ... `slot8.state`, and `undo.state` for undoing a load). Save states from an older version of the game can't be loaded |
| `menu_art.bmp`, `menu_logo.bmp` | The title screen and its logo, made from your ROMs: the logo is drawn faint behind the menu's settings (in the strip on the left with the older menu styles). Put your own `menu_art.png` next to them to use that instead |
| `bezel.png` | Yours to add, if you like: a picture (any size, transparent parts allowed) shown beside the game with **Picture > Sides: Bezel art**. It is drawn only outside the game's picture, so it never covers the play or moves the aim |
| `bbust2.log` | What happened in the last run. `bbust2.old.log` is the run before |
| `setup.log` | What Setup did |
| `roms\` | Setup's copies of your `bbust2.zip` and `hng64.zip`, which the game reads its ROMs from, and `zips.txt`, its list of where each file is |
| `SDL2.dll`, `gamecontrollerdb.txt` | Controller support. A newer `gamecontrollerdb.txt` from SDL_GameControllerDB can replace this one |

To start completely fresh, delete `settings.ini`, `controls.ini` and `nvram.bin` while the game is closed.

## Troubleshooting

<details>
<summary><b>Setup says a ROM file is missing or wrong.</b></summary>

Setup names the file. Both sets must be complete, and `hng64.zip` must include the I/O board file
`tmp87ph40an.bin` (older MAME sets don't have it).
</details>

<details>
<summary><b>Player 3 can't join.</b></summary>

Menu, System page, **Players: Three**. See [Two or three players](#two-or-three-players).
</details>

<details>
<summary><b>My second mouse moves player 1's sight.</b></summary>

Set Controls → **Mice** to **One per player**, then click once with each mouse in turn: the first click
claims the next free gun. **Choose mice again** starts over.
</details>

<details>
<summary><b>My controller isn't detected, or its buttons are in odd places.</b></summary>

Press any button on it: pads that aren't in the controller list wait for a first press. Then set its buttons
on the Controls page (one press per control). A newer `gamecontrollerdb.txt` from
[SDL_GameControllerDB](https://github.com/mdqinc/SDL_GameControllerDB) in the install folder may know it.
Steam can also take over PlayStation and Switch pads while it runs (Steam Input); if a pad acts oddly with Steam
open, turn Steam Input off for that pad or close Steam. Please report pads that don't work, with `bbust2.log`
(it names every controller it sees).
</details>

<details>
<summary><b>The picture looks wrong.</b></summary>

Press **F9** to switch between Enhanced and Original graphics. If Original is right and Enhanced is not,
update your graphics driver, and please report it with `bbust2.log`.
</details>

<details>
<summary><b>The game runs slowly.</b></summary>

Set **Quality** to Auto (Picture page): it starts sharp and steps down by itself if your graphics card can't
keep full speed. On a handheld PC or an older laptop, choose **Low**: the arcade's own resolution with no edge
smoothing. Original graphics (F9) is lighter still. If it is still slow, please report it with `bbust2.log`:
every 10 seconds it notes the speed and how long the processor and the graphics card took for each frame.
</details>

<details>
<summary><b>Steam Deck and Linux.</b></summary>

ReBusters 2nd is made for Windows, but runs through Steam's Proton. Add `Setup.exe` to Steam as a non-Steam
game, force a Proton version in its Compatibility settings and install; then do the same for `ReBusters2nd.exe`
in the install folder. On the Deck, set **Quality** to Low (or keep Auto), use borderless full screen, and on
the OLED model set the screen to 60 Hz in the Performance menu so the game's 59.43 frames a second show evenly.
The touchscreen and trackpads can stand in for the mouse gun. Not tested on a Deck by us: reports and logs
welcome.
</details>

<details>
<summary><b>No sound.</b></summary>

Check Volume and Mute on the Sound page, and **Sound output** there (Automatic follows Windows; or pick the speakers or headphones by name).
</details>

If something else goes wrong, please [open an issue](../../issues) and attach `bbust2.log` from the install
folder, and `setup.log` if the problem was with installing. For an online problem, the logs from both players
help.

## Known gaps

- Not yet compared frame by frame with the arcade board; reports of anything that looks or sounds wrong are
  welcome.
- PC light guns, several mice, three controllers and online play are experimental (see the top).
- Online play is for two players and connects directly (no lobby).
- The sound chip's echo effect isn't reproduced. The game does use it, but nobody has worked out exactly how
  the chip produces it (MAME doesn't reproduce it either), and inventing one would only be a guess.
- **Two unused songs are left out.** Fans have found two pieces of music the arcade game never plays, known as
  "The Strange Visitor" and "Othello" (the second has been suggested as a continue-screen theme). "The Strange
  Visitor" is in the game's sound data but nothing in the game ever plays it; "Othello" isn't in the game's
  sound data at all. Nobody knows where either was meant to go, so ReBusters 2nd plays the music exactly as
  the arcade game does rather than guess.
- Setup is not code-signed. Windows only.

## For developers

- [docs/DEVELOPING.md](docs/DEVELOPING.md): building from source, the tools, the test options.
- [NOTES.md](NOTES.md): the working diary. It records what was found in the game and the hardware, and why
  things are the way they are.

## About and credits

ReBusters 2nd is made the same way as [ReBuriki](https://github.com/QuietClubGames/ReBuriki) and ReSho 64: the
arcade program is translated into a native Windows program (a *static recompilation*), and portable code
stands in for the arcade hardware.

Made with Claude, Anthropic's AI model. It stands on [MAME](https://www.mamedev.org/) and its Hyper Neo Geo 64
driver (the hardware code is ported from it), [N64Recomp](https://github.com/N64Recomp/N64Recomp) by Wiseguy,
[SDL](https://www.libsdl.org/) and [SDL_GameControllerDB](https://github.com/mdqinc/SDL_GameControllerDB) for controllers,
[ReBuriki](https://github.com/QuietClubGames/ReBuriki) and [ReLayer](https://github.com/QuietClubGames/ReLayer).
Licences: [LICENSE.md](LICENSE.md).

**Thanks to [jackiebrown098](https://github.com/jackiebrown098)** for contributing light-gun outputs (recoil, damage,
ammo and life for Hook of the Reaper and Retro Shooter RS3 Reaper guns), bezel artwork support and a crosshair option,
tested on a real cabinet ([issue 4](https://github.com/QuietClubGames/ReBusters2nd/issues/4)), and to everyone who
has reported problems and suggested improvements on the issues page.

<sub>A fan project, not affiliated with or endorsed by SNK or ADK. Beast Busters and Hyper Neo Geo 64 are
trademarks of their owners.</sub>
