# ReBusters 2nd

**Beast Busters: Second Nightmare, rebuilt for Windows.** An unofficial PC version of SNK and ADK's 1998
Hyper Neo Geo 64 light-gun shooter, made the same way as [ReBuriki](https://github.com/QuietClubGames/ReBuriki)
and ReSho 64. The arcade program is translated into a native Windows program (a *static recompilation*), and
portable code stands in for the arcade hardware. It is not an emulator.

> **This does not include the game.** You need your own legally obtained copies of two arcade ROM sets, as
> MAME names them: `bbust2.zip` (Beast Busters: Second Nightmare) and `hng64.zip` (the Hyper Neo Geo 64 system
> ROMs). Setup builds the game from them on your PC.

Status: **early test release.** In automated tests it plays the whole game, from power on to the ending, with
three players. It has not yet been compared frame by frame with the arcade board.

> **Experimental, not yet tried on real hardware:** PC light guns (Sinden, GUN4IR and others), several mice at
> once, three controllers at once, and online play between two PCs. These all pass tests on one PC with
> simulated devices and a simulated internet connection, but nobody has played them for real yet. So far the
> game has been played for real with one mouse. Reports of how the rest works for you are very welcome.

## What it adds

- **Guns without a light gun.** The mouse is a gun: point, click to fire, right-click to reload, middle-click
  for a bomb.
- **Up to three players on one PC.** Each player can have their own mouse, controller or keys. With
  "one mouse per player", each mouse's first click claims the next gun.
- **PC light guns.** Sinden, GUN4IR and the like point straight at the screen. A white-border option is
  included for Sinden.
- **Controllers.** Stick aiming gets faster the further you push the stick. There are two ready-made
  layouts, and everything can be remapped.
- **Sharper 3D.** The 3D is redrawn on your graphics card at your screen's resolution. F9 switches back to
  the arcade's own 512x448 picture.
- **Display options.** Window, borderless or exclusive full screen; 4:3, stretched or whole-number scaling;
  sharp, smooth or scanline filter.
- **Arcade settings in a menu.** Free play, a two- or three-gun cabinet, difficulty, blood and gore,
  language, demo sound, and coin and continue prices.
- **Online play (experimental).** Two players over the internet or a home network, with rollback, connecting
  directly.

## Install

1. Unzip `ReBusters2nd-Setup.zip` anywhere and run `Setup.exe`.
2. Choose your `bbust2.zip` and `hng64.zip` and where to install, then press **Install**.

Setup checks the ROMs by checksum, builds the game on your PC and adds shortcuts. Nothing is downloaded.
The guide that ships in the package (`README.txt`) covers playing, the menu, online play and troubleshooting.

## Controls

Each of the cabinet's three guns has a trigger, a pump (reload) and a bomb button.

| | Player 1 | Player 2 | Player 3 |
|---|---|---|---|
| Aim | Mouse, or arrow keys | R F D G | I K J L |
| Fire / reload / bomb | Left / right / middle click, or Z X C | A S Q | U O P |
| Start / coin | 1 / 5 (mouse: forward / back side buttons) | 2 / 6 | 3 / 7 |
| Menu | Tab or Esc | | |

**Two or three players?** The arcade machine came as a two-gun or a three-gun cabinet, and the operator told
the game which. That is the menu's **Game > Players** setting. New installs start at **Three**. If a third
player can't join (for example with save data from an older version or copied from elsewhere), set it to
Three. **Free play** is a separate setting on the same page: with it on, each player just presses their Start.

Controllers (the first three connected are players 1-3), Standard scheme: either stick aims; right trigger or
A fires, right bumper or X reloads, left bumper or B throws a bomb; Back = coin; Back + Start = menu.

## For developers

- [docs/DEVELOPING.md](docs/DEVELOPING.md): building from source, the tools, the test options.
- [NOTES.md](NOTES.md): the working diary. It records what was found in the game and the hardware, and why
  things are the way they are.

## Credits

Made with Claude, Anthropic's AI model. It stands on [MAME](https://www.mamedev.org/) and its Hyper Neo Geo 64
driver (the hardware code is ported from it), [N64Recomp](https://github.com/N64Recomp/N64Recomp) by Wiseguy,
[ReBuriki](https://github.com/QuietClubGames/ReBuriki) and [ReLayer](https://github.com/QuietClubGames/ReLayer).
Licences: [LICENSE.md](LICENSE.md).

<sub>A fan project, not affiliated with or endorsed by SNK or ADK. Beast Busters and Hyper Neo Geo 64 are
trademarks of their owners.</sub>
