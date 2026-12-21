# Beast Busters: Second Nightmare recomp: working notes

A static recompilation of Beast Busters: Second Nightmare (SNK / ADK, 1998, Hyper Neo Geo 64; MAME set
`bbust2`), built from ReSho 64 (`D:\SamSho 64`), which was built from ReBuriki (`D:\Buriki`). Their
`NOTES.md` files are the reference for the board and the runtime; this file has only what differs.

## Where things stand (2026-11-21, first session)

- Translated (1,587 game functions + 35 BIOS services), compiles, links: `recomp\bbust2.exe`.
- Headless: power on, warning, SNK logo, story, attract cut-scenes, title, how-to-play, high scores, demo
  play: 20,000 frames with no error. A scripted game (coin, start, Stage 1) plays.
- Window with the enhanced (Direct3D 11) renderer: title and Stage 1 at full speed.
- **Guns:** aim and buttons work through the I/O board's real firmware. The mouse is player 1's gun
  (left fire, right pump, middle bomb); keys / d-pad / stick move the sight. Checked with scripted aim at six
  pixels: the game's sight lands centred on each. **Not yet tried with a real mouse by a person.**
- Since then (sections below): three players on mice / keys / controllers, the arcade options in the menu,
  proportional stick aiming, a light-gun border, online play with aim, a whole-game graphics check, the
  name **ReBusters 2nd** and the installer. Not done: menu art, widescreen.

## Layout and loading (like Buriki One, not like Samurai Shodown 64)

- Cart header +0x50: source 0x04100000, destination 0, 0x100000 words (4 MB), entry **0x80008000**. The BIOS
  copies cart 0x100000-0x4FFFFF to RAM 0 and jumps there; there is no loader of the game's own.
- `tools/build_image.py` writes `work/bbust2_ram_80000000.bin` (that 4 MB) and the 16 MB program.
- RAM: 0x80000180 exception handler (by hand in `hw.cpp`); 0x80004000-0x80007FFF an exact copy of the BIOS
  services (BIOS 0x8000); 0x80008000-0x80089440 the game's code (the only range recompiled, `GAME_RANGES` in
  `tools/sections.py`); then data. gp = 0x80181F90, stack starts at 0x80008000, bss 0x801840D0-0x801BE0D0.
- Interrupts: the handler pushes 0x48 bytes, then 0x18 more, and calls the dispatcher **0x8000F890** (Buriki
  One's shape). `hw_events` does that. Syscalls go to the BIOS; other exceptions to 0x8000F190 (crash path).
- ROMs (MAME `ROM_START( bbust2 )`): program `004-pr01a..04a` (two pairs); tiles `sc01-04` (16 MB, two
  pairs); sprites `sp01-08`; textures `tx01-04` (the other twelve are copies); vertices `vt01-03` (one bank,
  0xC00000); sound `sd01-03`.

## Kernel functions (`runtime/kernel.cpp`, `ignored` in `bbust2.toml`)
- 8000AA10 TLB entry (Buriki's 800C5C90), 8000AAE0 random (cycle counter, table at 0x80089590),
  8000EC90 / 8000ED90 / 8000EE90 / 8000EF90 / 8000F090 cache and FPU control (nothing to do; the
  registers they leave are set), 8000F190 crash path (hw_fatal). BIOS: the same four as ReBuriki.
- `tools/find_kernel_funcs.py` now also flags `cache` instructions (N64Recomp stops on them).

## BIOS services
- This game calls BIOS services through a dispatcher, `func_800158B0`: the service's address is read from the
  table at 0x80004000 (BIOS 0x8000). It uses many more of them than the fighting games (video reset 9FC08148,
  text 9FC08270 / 9FC08228, ...). So the BIOS section now has every entry of that table
  (`tools/bios_seeds.txt`), except **9FC08C00**, whose jumps N64Recomp can't follow (not seen called).
- The services call each other with `bal` and return with `jr` through a register holding a copy of ra
  (t8, t9, t1, s0, s6, v1, a0). N64Recomp emits those as calls through a pointer, which called address 0.
  `tools/fix_generated.py` turns every such `jr` inside a `func_9FC...` into a return (18 of them).

## Translator fixes
- Jump table walked with a pointer in `func_80017AB0` (jr at 0x80017B30, table 0x800A4320, six entries):
  `tools/manual_jump_tables.txt`.

## Gun aim (2026-11-21)
- MAME `hng64_shoot`: IN0 = P1 trigger 01, pump 02, bomb 04, P2 the same at 10/20/40; IN1 = P3 01/02/04,
  start 1-3 10/20/40; IN2 = coin 1-3 01/02/04, service 1-3 10/20/40, test 80; IN3 = debug switches; AN0-AN5
  = X/Y of guns 1-3 (MAME: AD stick, reversed). The I/O MCU's ADC reads them (`io_board.cpp`
  `analog_in`), so the real firmware passes them to the game.
- The game's own how-to-play says: move the gun to move the sight, pull the trigger to fire, pull the pump to
  reload, press the button for a bomb.
- **Measured** (script `p1x:` / `p1y:` raw values, the sight is sprite #128, 32 x 32, `BBUST2_SPRITES`):
  sight centre x = 256 + (128 - adc_x) * 2, y = 192 + (128 - adc_y) * 2 on the 512 x 448 picture. Both
  reversed, 2 pixels a step: adc_x 255..0 spans the whole width, adc_y 224..0 the whole height (the guns
  could point a little above the screen). That is with a fresh save memory; a gun adjustment in the Test menu,
  if there is one, would change it (not looked at).
- `input.cpp aim_to_adc` uses that. Script controls `p1px:X` / `p1py:Y` aim at a pixel through the same
  conversion; checked at six points (corners, edges, centre): the sight's sprite lands at X-16, Y-16 each time.
- Mouse: `fe_read_mouse` (pointer on the 4:3 picture from `picture_rect`, so it is right in every picture
  shape; widescreen sides clamp to the arcade edge). It sets player 1's aim whenever it moves; buttons follow
  Windows' left-handed setting. The Windows pointer is hidden over the game (the game draws a sight).

## Gun speakers (2026-11-21): the missing sounds
- The user's report after the first play: no sound for reloading, the continue screen or its countdown.
- Cause: the sound chip can send each voice to the stereo pair and/or one of eight individual outputs.
  The cabinet has a speaker in each gun on three of them (MAME `hng64_audio_bbust2`: OUT2 gun 1, OUT7
  gun 2, OUT6 gun 3). The fighting games' port ignored the individual outputs (on their boards those are an
  optional rear speaker and subwoofer), so everything for the guns was lost.
- Fix (`l7a1045.cpp`): sends to OUT2 / OUT7 / OUT6 are mixed into the stereo pair, panned left / centre /
  right (gains 230/90, 170/170, 90/230 out of 256). MAME's send formula; its output order (`channel_remap`).
- Checked with a recorded scripted game (12,000 frames): 1.63 million samples went to gun 1's speaker (all
  previously dropped), about 64,000 each to guns 2 and 3; the level rises at each pump press; 2 clipped
  samples in the whole recording. The sound run's last log line now counts samples per output.

## Frame rate (2026-11-21)
- Picture: the game sets 512 x 448 (tcram 0x08 = 0x200 / 0x1C0); MAME `tcram_w` gives that mode 59.430077 Hz,
  "appears to sync with hardware". The front end already paces to 59.43 Hz. Correct.
- Game speed: with ReBuriki's untuned 50,000 ticks a frame the game ran out of time in play. `BBUST2_LOGVBL`
  showed 27-43 of every 600 vblanks arriving inside `func_8001F7D4` (deep in the frame's work) instead of the
  idle wait, and the game's step counter **0x801824F0** (+1 per game step) went up 573 in 600 frames: about
  4.5% slow, more in busy moments.
- Default now **400,000** (`main.cpp`). The fixed tick delays that stand for hardware time (3D list FIFO
  interrupt 200, I/O MCU catch-up slice 256, MCU INT0 pulse 32) are scaled by ticks_per_frame / 50000, so they
  last the same game time as before.
- Checked: 20,000 frames of scripted play (constant fire and reload, a continue, game over, a new game):
  0x801824F0 +600 in every one of 23 windows of 600 frames; every vblank arrives in the idle wait
  (`func_80015294` or `func_8000F790`, both at sp 0x80007FC0). Sound samples for 20,000 frames: 14,866,753
  (59.43 Hz x 44.1 kHz expects 14.84 M; 14,865,765 at the old budget), so sound timing is unchanged.
  A paced 1195 x 896 window with enhanced graphics: 59 fps in every report through play, the picture taking
  about 1.4 ms of each 16.8 ms frame. Headless speed went from about 183 to 163 frames a second.
- Not known: whether the real board slows down in its heaviest scenes. A reference video of the arcade would
  tell; the recomp now never slows down.

## Three players and several mice (2026-11-21)
- **Cabinet size.** Test menu > SYSTEM OPTIONS > COIN/CREDIT SETTING > CREDIT DISPLAY is 2 or 3: the number of
  guns. The game's default is 2, which shows two player panels and ignores player 3. Save memory byte 0x2022
  (1 = two, 2 = three); found by toggling it and comparing save memory files (an exit from the whole options
  menu is needed before the game writes it).
- **Settings in RAM.** The save memory's settings block (0x2000: "(C)ADK Fri Jun 12 16:22:40 1998", one byte per
  option from 0x2020) is copied at power on to RAM 0x8019B670 (`func_800162E0`, which also writes the defaults to
  a blank save memory; `func_80015A88` fills in the region from BIOS byte 0x4000), and the game reads the copy.
  CREDIT DISPLAY is further copied once, by `func_80020D60`, to the word gp + 0x257C (0x8018450C), which about
  80 places read as the number of guns. `hw_game_option_set` writes the save memory, the RAM copy and, for this
  option, that word: changes apply at once, no restart.
- **Default three.** A new install (no nvram.bin) sets CREDIT DISPLAY 3 a few seconds after the game has written
  its defaults (`fe_nvram.cpp`; only in a window, where the save memory is kept). Checked at real speed with a
  fresh save memory: three players join on the very first start. Menu: Game > Players (Two / Three).
  The user's own `recomp\nvram.bin` (made before this) was set to three by hand; the old one is
  `recomp\nvram_before_3players.bin`.
- **Controls for three.** Keys, controller layouts, controls.ini (`p3_...`) and the menu's Player choice have a
  player 3; the third connected controller is player 3. Keys: P3 aims with I K J L, U fire, O pump, P bomb,
  3 start, 7 coin. Controller schemes renamed for a gun game: Standard (RT or A fire, RB or X pump, LB or B bomb,
  both sticks aim) and Face buttons (A fire, B pump, X bomb). controls.ini names: up down left right trigger
  pump bomb unused start coin. Input scripts accept p3... and coin3.
- **Mice** (`frontend/fe_mice.cpp`, menu Controls > Mice): "One player" (default) keeps the Windows pointer as
  player 1's gun. "One per player" reads every mouse through Raw Input; each mouse's first left click makes it
  the next free player's gun (that click doesn't fire); "Choose mice again" forgets the assignments. Mice that
  report movements move their sight by `mouse_speed` percent of a window pixel per count; devices that report
  positions (most PC light guns, pen tablets) point directly (screen or whole desktop coordinates, then the 4:3
  picture). Buttons: left fire, right pump, middle bomb (swapped for left-handed Windows), back side button coin,
  forward side button Start (also in "One player" mode). While players own mice the pointer is kept inside the
  window (ClipCursor), released when the menu opens or the window loses focus.
- **Tests.** `BBUST2_TEST_MICE="F:D:dx,dy,buttons;..."` makes up Raw Input from mouse D on frame F (window runs;
  it also leaves the real pointer unclipped). Three made-up mice joined by click order, put in coins and pressed
  Start with their side buttons, and moved: the three sights ended within a pixel of the expected places
  (blue 112,108 / red 368,208 / yellow 240,332 sprite corners). Scripted three-player game: three sights at the
  aimed pixels. Not tested: real second and third mice, a real PC light gun, a third real controller.
- **Open:** the game also reads and writes 0x1F804000-0x1F804FFF (three records about 0x40C apart, perhaps one per
  player), past the 16 KB save memory. MAME maps nothing there either; nothing seen going wrong.

## Arcade options (2026-11-21)
- Found with `tools/testmenu.py` (rewritten for this game's Test menu: BOMB moves the cursor, TRIGGER enters or
  changes, each press held 20 frames; a change is saved only after leaving the menus, so every walk ends at
  EXIT). The settings block: save memory 0x2000 "(C)ADK Fri Jun 12 16:22:40 1998", then one byte each:

  | nvram | Test menu | values |
  |---|---|---|
  | 0x2020 | (region the block was made for) | 1 Japan, 2 USA, 3 Korea, 4 export (the BIOS's) |
  | 0x2021 | COIN/CREDIT > FREE PLAY | 0 off, 1 on |
  | 0x2022 | COIN/CREDIT > CREDIT DISPLAY | 1 = two guns, 2 = three |
  | 0x2023 | COIN/CREDIT > COIN | 0-8 = 1-9 coins for 1 credit, 9-16 = 1 coin for 9-2 credits |
  | 0x2024 | COIN/CREDIT > CONTINUE | 0 = 1 coin 1 credit, 9-16 as COIN (1-8 not offered) |
  | 0x2025 | GAME OPTIONS > DEMO SOUND TRACK | 0 all the time, 1 once every 2, 2 once every 4, 3 BGM off, 4 sound off |
  | 0x2026 | GAME OPTIONS > LANGUAGE | 1 Japanese, 2 English |
  | 0x2027 | GAME OPTIONS > DIFFICULTY | 0 easy, 1 normal, 2 hard, 3 hardest |
  | 0x2028 | GAME OPTIONS > VIOLENCE | 0 green blood no meat, 1 green + meat, 2 red no meat, 3 red + meat |

- Defaults by BIOS: Japan language 1, violence 1; USA language 2, violence 3; export language 2, violence 1;
  Korea language 2, violence 0. Changing the BIOS keeps an existing block (0x2020 is not rewritten).
- `tools/optram.py`: with each option changed, the only RAM difference at frame 1500 is the RAM copy
  (0x80199670 + offset; language also changes text drawn), so `hw_game_option_set` writing the save memory
  and the copy applies an option at once. Free play checked: Start with no coin goes through the how-to-play
  screens into Stage 1.
- Menu: all of them on the Game page (Players, Free play, Difficulty, Blood and gore, Language, Demo sound,
  Coin price, Continue price; the prices are greyed out with free play on), then the BIOS region.

## Stick aiming (2026-11-21)
- Sticks no longer act as 8-way directions: `fe_read_sticks` gives each player's stick deflection (dead zone
  taken out and rescaled), and `step_aim` (input.cpp) moves the sight at 1.25 screens/s x tilt squared x
  the Stick speed setting, building to 1.5x after 0.5 s at full tilt. Keys and the d-pad start at 0.6 x 1.1
  screens/s and reach 1.25 x after 0.4 s. Measured in Stage 1 (sprite #128): full tilt 15 frames moved the
  sight 170 px, keys 15 frames 104 px, as computed.
- Menu: Controls (second group) > Stick speed, 25-300 %. settings.ini `stick_speed`.

## Light-gun border (2026-11-21)
- Display > Light-gun border (Off / Thin / Medium / Thick = 2 / 3.5 / 5 % of the window's height): a white frame
  round the picture for Sinden guns. `picture_rect` fits the picture inside the frame, so nothing is covered
  and mouse / light-gun positions map to the smaller picture; `draw_gun_border` (fe_d3d11.cpp) draws it.
  settings.ini `gun_border`.

## Online play (2026-11-21)
- The controls word is 32 bits (protocol 2, build string "BBust2 netplay 1"): buttons in bits 0-9, the gun's
  X and Y values (as the I/O board reads them) in bits 10-17 and 18-25. Each PC sends its own Player 1
  controls; its own sight is kept in `g_local_aim` (moved by its mouse, stick and keys, not part of the saved
  state). Host = player 1, joiner = player 2; player 3's gun is centred and unused online.
- `WAIT_SP` is this game's: 0x80007FC0 (both its wait loops, `func_8000F790` and `func_80015294`, `BBUST2_LOGVBL`).
  With ReSho 64's value no state was ever saved and online play ran in lock step (waiting for the other PC every
  frame). Save-state test (`BBUST2_SAVETEST=5000,8,40,loop,novideo`): 40 of 40 replays identical.
- The aim travels XOR 0x80 / 0x70 so that the all-zero word (frames before any controls) is the screen's centre,
  as in an ordinary run.
- `tools/netplay_test.py` gives both copies random aim as well (every script step names `px` / `py`). Results:
  5,000 frames 30 ms +10 2% loss pass (381 / 90 rollbacks, 0.9 ms a replayed frame); 12,000 frames 80 ms +30 5%
  loss, seeds 3 and 5, pass 199 of 199; 8,000 frames delay 3, 120 ms +40 10% loss pass 133 of 133.
- The memory comparison leaves out the dead stack below `WAIT_SP` and the sound queue words gp + 0x2410..0x242F:
  before that, about one check in 200 differed there (the sound board runs outside the rollback, so its answers
  can reach the two PCs a frame apart) and the next check agreed; the games always ended identical.
  `BBUST2_NET_DUMP=folder,first,last` saves main RAM of the checked frames (first = 0: page hashes of all of them).
- Not tried between two real PCs.

## Graphics check (2026-11-21)
- `tools/autoplay.py` writes a script in which three players sweep their sights, fire, reload, bomb and press
  Start (free play); `tools/compare_renderers.py` puts the headless renderer's dumps next to the enhanced
  renderer's window screenshots of the same frames.
- Headless, 160,000 frames (`autoplay_long.txt`, free play): the three computer players clear all six stages and
  the final boss, see the ending, the BEST UNIT table and the attract loop again. Frames every 300 / 400 looked
  at stage by stage: nothing missing, wrong-coloured or broken was seen (none checked against a reference).
- Enhanced renderer, the first 60,000 frames (Stages 1-4) at the same frames: matches the headless pictures
  throughout. The two runs drift apart by a frame or so (scores 10 points apart, a hit flash in one and not the
  other): a window run reads the real clock, so it is not the same run; not a drawing difference.

## Widescreen
- ReSho 64's widescreen picture shape and its two options are left out of the menu (settings clamp the shape
  to 0-2): not made for this game yet.

## Name and installer (2026-11-21)
- The PC version is **ReBusters 2nd** (file names ReBusters2nd), chosen by the owner. `product.h`,
  `tools/install/product.py`, the README files and Setup's texts updated; Setup's ROM list is this game's
  (26 files of bbust2.zip by size and CRC).

## Menu art and icons (2026-11-21)
- The owner chose the title screen without the guns and text along the bottom. All of that (SNK logo,
  copyright line, coin / credit lines, PRESS START, the guns) is tilemap layer 0; the logo is sprites #128-137
  and the building is 3D. `BBUST2_TITLE_ART=file.bmp` (video.cpp) plays to the title (known by sprite #128 at
  0x00F00090, tile 0x30D00C; first seen at frame 3293 from a blank save memory), hides layer 0, saves the
  frame 150 frames later and exits. Same picture with the Japanese and USA BIOS.
- Setup (`build_from_rom.py`, `make_rom_art`) does that with the newly built game, puts it next to the game as
  `menu_art.bmp` (the menu loads it like a player's own menu_art.png, which still wins), makes the game's icon
  from a 420-pixel square round the logo (`tools/install/rom_art.py`, plain Python: BMP in, PNG-in-ICO out) and
  links the game again with it. Nothing made from the ROMs is in the download. If any of it fails the install
  goes on with a plain menu and the gun-sight icon. Uninstall removes menu_art.bmp.
- Setup.exe's own icon (it exists before any ROM is chosen) is our own drawing: a red and gold gun sight on the
  menu's dark tile (`make_package.py`, `make_icon`). It replaces ReSho 64's "64" tile.
- `menu_art.cpp` (ReSho 64's fighter illustrations) is now an empty list.

## Developers' menu and hidden things (2026-11-21)
- Looked for anything hidden (the owner asked about uncensored options and unlockables): the program ROM's text
  searched for debug, secret, cheat and the like, and the developers' menu found and tried.
- **Gore:** the most there is, red blood with flying body parts ("MEAT ON"), is the operator's own VIOLENCE
  setting, already on the Game page ("Blood and gore: Red blood"). Nothing beyond it in the code. The USA BIOS
  defaults to it; Japan and export default to green blood with parts, Korea to green without.
- **Developers' menu** (`tools/devmenu.py`): the game's main loop runs the mode word gp + 0x530 (0x801824C0)
  through a switch at 0x800B0028 (`func_80021620`); it starts at 3 (normal boot). Mode 1 sets up and mode 2 shows
  "MAIN MENU" (table at 0x800AFE00: { mode, label }; built "Tue Jul 28 02:01:33 1998"): PLAY ST1-ST5 (modes 0x0A,
  5-8), INTERVAL 0-4 (the briefings; 4 leads to the FINAL STAGE), DAILY STAGE DATA (bookkeeping), DEBUG MODE
  ("Design Check", a tile / sprite / palette viewer), DEMO LOOP, GAMEOVER, ENDING, COUNTRY EDIT, CONFIG, and the
  violence, country and machine-code lines. Opened here by poking the mode word to 1.
- It moves with input byte IN3 (bits 0 up, 1 down, 4 choose). The gun cabinet leaves IN3 unwired, so the
  developers must have had a pad there. `in3:NN` in an input script (decimal, active low) presses it. The game's
  input words are at 0x80192050 + port * 0x6C (+4 pressed, +6 repeat), filled by `func_8000D788` from the I/O
  board's bytes (port 1 = IN2 << 8 | IN3).
- PLAY ST*n* with nobody in the game goes straight to GAME OVER; a coin and Start then start a normal game from
  Stage 1, so stage select does not work as it is. Not looked into further.
- The high-score initials have a word filter (0x801745B0: four rude words).
- Nothing else found: no secret options, cheat codes or unlockables in the text.

## The mouse in the menu (0.1.1, 2026-11-21)
- `ui_mouse` (menu.cpp): while drawing, the menu records its click targets (page names, the Q / E keys, rows,
  the ‹ › arrows of the chosen row, slider tracks) and the pointer is tested against the last frame's. Moving
  onto an enabled row chooses it (as the arrow keys would); a click is Enter on that row, or Left / Right on an
  arrow, or sets a slider where it was clicked; a page name switches page; the wheel is Up / Down; right click
  is Back. A soft glow marks what the pointer is on (`hover_glow`). fe_window.cpp queues WM_MOUSEMOVE,
  WM_LBUTTONDOWN, WM_RBUTTONDOWN and WM_MOUSEWHEEL in the menu's coordinates (1080 units tall) only while the
  menu is open; fe_menu_host.cpp hands them over with the keys. The pointer now shows over the open menu in
  full screen too. Ignored while a control is being changed or a dialog is up; right click cancels typing.
- fe_mice.cpp: after the menu has been open, mouse buttons count again only once all are let go, so the click
  that closes the menu doesn't fire the gun.
- (A start-up notice of the menu keys was tried and taken out again: the owner wanted that only on the project
  page. `ui_toast_for` stays for longer notices.)
- Tested in a window with posted mouse messages: hover, the arrow click, a page click, the wheel and right
  click all do what they should (pictures were in recomp/mtest).

## Mouse buttons (0.1.1)
- settings `mouse_fire`, `mouse_reload`, `mouse_bomb`, `mouse_coin`, `mouse_start`: 0 left, 1 right, 2 middle,
  3 back, 4 forward, 5 none (defaults 0-4), for every mouse in both Mice modes (`fill` in fe_mice.cpp). The
  fire button is also the one whose first click claims a gun. Menu: Controls, Show: Mouse buttons (a third
  group), with "Mouse defaults". Checked with made-up mice: with fire on the right button a left click no
  longer claims a gun and a right click does.

## CRT filter (0.1.1)
- Screen filter CRT and CRT (curved) (`FILTER_CRT`, `FILTER_CRT_CURVED`; settings `screen_filter` 3, 4), in
  fe_d3d11.cpp's picture shader. Our own, in the manner of Timothy Lottes' public-domain CRT shader (the
  better-known CRT-Royale and CRT-Guest-Advanced are GPL, which this MIT project can't take in): 224 lines as
  gaussian beams (exp2(-8 d^2) between the two nearest lines, sampled bilinearly), a 5x3 glow at 16%, an
  aperture grille on the screen's pixels (one channel 1.12, the others 0.72), x1.38, in squared light. Curved:
  `crt_warp` (fe_internal.h) bends the picture, with soft corners and slight shading; the pointer's picture
  position goes through the same function (`video_screen_to_picture`, `video_cursor_on_picture`), so aim
  follows the bend. Works on the enhanced picture too (its filters pass copies it and draws it back).
- Compared at frame 4800 of the autoplay script (Stage 1) against Sharp and the old Scanlines.

## Music: what each stage plays, and an unused song (2026-11-21)
- `BBUST2_SNDCMDS=file` logs every command the game gives the sound board; `BBUST2_SND_INJECT="F:LATCH;..."`
  gives the board a command on frame F (sound.cpp). Music is command 0x01nn (latch 0x01nn0040), 0x0081 stops.
- The sound data has 11 songs, BGM 0-10 (0x0100-0x010A); 11 and up are silent. The operator's SOUND TEST
  lists only 0-5. BGM 6, 7 and 8 are full looping songs (checked 45 s each); 9 and 10 are short.
- Whole game (autoplay_long.txt, 160,000 frames): story BGM 0; Stage 1 BGM 2; Stage 2 BGM 5; Stage 3 BGM 4;
  Stage 4 BGM 3; each boss: BGM 6 (approach) then BGM 1 (fight), except Stage 4, whose boss keeps BGM 6; stage
  clear BGM 9; the final stage starts with a stop and asks for **no music** until BGM 7 at the last boss
  (about 7 minutes of play in the test); BGM 10 at the end. **BGM 8 is never played.**
- The stage scripts start music through `func_8003105C` (records { func, &arg } in the stage data, arg =
  0 stop, 1 BGM 1, 2-5 BGM 2-5, 6 BGM 7, 7 BGM 8, 8 BGM 6). Its 14 uses: per stage a stop and the stage song,
  BGM 6 and BGM 1 for the bosses (Stage 4: BGM 6 only), and for the final stage just the stop (record at
  0x800F67A8, arg halfword 0x80183CE2 = 0). Entry 7 (BGM 8) is in the switch but no script uses it, and no
  other code asks for 0x0108: a finished song with nowhere to play, while the final stage's first part is
  silent. That fits the report that some stages were meant to have music. (Our emulation is not the cause:
  the game's own code never asks for music there.)
- Checked without the autoplay's Start presses (developers' menu, `tools/devmenu.py`): INTERVAL 4 -> the final
  stage still asks for no music (stop at the results, then nothing through the helicopter and the red boss);
  ENDING plays BGM 10 over the ending's text and keeps it. In the autoplay run BGM 10 was cut after 7 frames
  only because Start was being pressed (it skips the ending). So BGM 10 is the ending's music, not unused.
  The ending's first ~25 s (the sunrise pictures) have no music by design of the same sequence.
- Song 8 repeats every ~88 s (envelope autocorrelation over 4 minutes), so it would fit a boss fight of any
  length; its switch entry sets the stage songs' volume (0x0530), not the bosses' (0x057F).

## Music sweep and the owner's report of two unused themes (2026-11-22)
- The owner read (on a wiki we must not visit) that the game has two unused themes, nicknamed there "Othello"
  (guessed to be a continue theme; the game has none) and "The Strange Visitor" (guessed for a cut-scene).
- Sweep: commands 0x010B-0x01FF all silent (2 s each), so there are exactly 11 songs, 0x0100-0x010A.
  By the code only song 8 is never played. 30-second clips of all 11 (recomp/songs/) were given to the owner
  to match by ear. Candidates for the wiki's second "unused" song: song 6 (in Stages 1-3 it plays only ~9 s
  as a boss arrives before song 1 takes over; only Stage 4's boss keeps it), and song 10 (the ending text,
  skipped by anyone who presses Start).

- The owner identified song 8 as the wiki's "The Strange Visitor" (guessed there for the start of a level) and
  supplied the soundtrack's "Othello" (Downloads, 21.7 s, 48 kHz, "OST"). Chroma comparison (12 pitch classes
  every 100 ms, every offset, also transposed; the method gives 0.998 for a clip of our own song 3) finds no
  match among the 11 songs: all score 0.61-0.70, transposed no better. So "Othello" is not a song the sound
  driver can play (commands 0x010B-0x01FF are silent). It may be on the soundtrack album only, or left in the
  sound ROM without an entry in the driver's song list; not looked for yet.

## Unused final-stage music option (tried, then taken out)
- **Taken out again (2026-11-22), the owner's decision:** nobody can know where the developers meant song 8
  ("The Strange Visitor") or "Othello" (guessed elsewhere as a continue theme) to go, so both stay out and the
  game plays exactly what the arcade code asks for. What follows is kept as the record of how it worked
  (halfword 0x80183CE2 = 7 makes the final stage's opening play song 8), should it ever be wanted.
- Checked that song 8 is played nowhere: 0x0108 appears once in the code (the switch); the 16 values the
  switch is given (14 stage-script records, 2 in `func_80087634`) are never written by code; every other call
  of the play routine (`func_800311C4`) passes a constant (0, 6, 7, 9, 10); the sound test stops at 5; song 8's
  sound matches no other song (envelope correlation <= 0.28).
- The final stage's script starts (time 0 of its timeline at 0x800F68F0) with the music record at 0x800F67A8,
  argument 0 ("stop": sends 0x0083 and counts it in gp + 0x25C0, a counter nothing reads). Setting the argument
  (halfword 0x80183CE2) to 7 plays song 8 through the same switch (volume 0x530). `hw.cpp`
  `apply_unused_music` sets it each frame from settings `unused_music` (menu: Audio), 0 while online.
  `BBUST2_UNUSED_MUSIC=1` turns it on in tests. Checked in the autoplay run: with it on, frame 117491-2
  sends 0x0530, 0x0108 where the original sends 0x0083; song 7 at the last boss replaces it as before.

## Known gaps wording, and the echo again (2026-11-22)
- The project page and the guide list the two unused songs as a known gap (names as the owner gave them), with
  the reason they are left out. "No widescreen yet" is gone: the owner decided widescreen won't be done.
- The delay ("echo") effect: `BBUST2_LOGFX=1` shows this game uses it like Buriki One (register 7 sends,
  destination 0xF, on voices 17, 23, 27, 29, 31; register A taps on most voices). As in ReBuriki's notes, how
  the chip combines those fields is undocumented (MAME: "How does the delay effect work?"), so it stays out
  rather than be invented.

## Leaving the operator menu (2026-11-28)
- Asked after ReSho 64's fix (there EXIT jumps to the BIOS start 0xBFC00000 and the recomp stopped with
  "indirect call to BFC00000"). This game never jumps there. Tested headless (Test at frame 1500, BOMB x7 to
  EXIT, TRIGGER at 1980): the screen went black for a frame and the operator menu started again, cursor at the
  top, and stayed there. No error, but no way back to the game short of quitting.
- Why: pressing Test sets the byte gp + 0x2610 to 1 (`func_80022BD4`, from input word 0x801843E6 bit 0x8000);
  only the power-on set-up `func_8002224C` clears it. The main task list ("* MAIN *", `func_800130A0`) runs
  `func_80079B68` every frame: if the byte is 1 it starts the menu (`func_800793A0` with 0x80079B00). The menu
  replaces the main tasks while open; EXIT brings them back, the byte is still 1, and the menu starts again.
  So EXIT only leaves through a power-on reset of the board. (The BIOS services EXIT calls on the way, 9FC09300,
  9FC08148 video reset and 9FC08270, are ordinary set-up, not a reset; `BBUST2_LOGJUMPS=frame` in stubs.cpp
  printed the function-pointer calls that showed it.)
- Fix: `func_80079B68` is written by hand (kernel.cpp, `ignored` in bbust2.toml). The first time it sees the
  byte set it starts the menu as before; when it sees it again (the menu was left, more than 30 frames later)
  it calls `hw_power_on_reset`: with a window `g_reset_hook` = `host_restart` (settings and save memory
  written, a fresh copy started, as System > Restart game); headless "[reset] ..." and exit 0 (the save memory
  is written by the usual exit handler). Leaving a sub-page (e.g. GAME OPTIONS > EXIT) only goes back to the
  main page, as before, and settings changed in the menu are saved (difficulty 0x2027 1 -> 2 checked).
- Its stack use and its two time steps (function entry, the branch target at 0x80079B8C) copy the recompiled
  function's: without them a clean boot left a slightly different word in dead stack (interrupts landed one
  step later: time is counted per function entry and branch target). With them: clean boot 3000 frames
  A946DC8D0893D232 before and after the change; 8000 frames of autoplay F6DE8383EAE0219B before and after; and
  booting the save memory written at the reset gives the clean-boot A946DC8D0893D232.
- Window test (2026-11-28, owner's go-ahead): the same presses as an input script in a window. At EXIT the log
  shows "[reset] ..." and "[frontend] restarting"; the first copy closed and a new one started at once, and
  six seconds later was on the power-on PARENTAL ADVISORY screen (stopped there by hand, since the restarted
  copy keeps the same command line and would replay the script). The save memory was written at the restart;
  only bookkeeping and date stamps changed (the window uses the PC's clock), none of the operator settings.

## The gun sound (2026-11-29, investigating)
- Report: "the gun sound is incorrect". Compared with the owner's six videos of a real board (YouTube rips, opus).
- CORRECTION, found later the same day: 0x25CA90 / 0x25DAD2 / 0x25EB08 below are NOT the player's gun. They
  play just the same with the trigger never pressed (the stage's own gunfire). The player's gun, found by
  comparing a run holding the trigger with one that never presses it:
  - the bang, main speakers, centred, no echo send (register 7 = 0x000F6061): 0x061431, 0x05E645 or 0x05D95D,
    step 0x555;
  - a looping, loud, broadband buzz (0x21AA4F, end 0x21C470, loop 0x1A30, step 0x661) that plays only into
    the gun's own speaker (send 0x04 at 0x7D = OUT2 = gun 1), started on the press (sound command 0x20AE) and
    stopped on the release (0x28AE).
  We mix the gun speakers into the PC's pair (k_out_mix), so that buzz is heard at about the bang's level.
  Measured in the autoplay's firing: the gun-speaker part alone is RMS about 2,200 against about 6,000 for the
  whole mix, steady for as long as the trigger is held. A recording of the cabinet's main sound wouldn't have it.
  `BBUST2_GUNSPK=0..256` (new) scales the gun speakers in the mix for tests; clips with it at 256, 64 and 0 are
  in `work\gun_compare`.
- Fix (owner chose it, 2026-11-30): menu Audio, **Gun speaker**: Off / Quiet / Full (settings.ini
  `gun_speaker` 0-2, default 1 = Quiet). `g_gun_speaker_gain` in l7a1045.cpp scales every send to OUT2/6/7
  (0, 64, 256 of 256), set by `apply()` in fe_menu_host.cpp; headless runs use Quiet; `BBUST2_GUNSPK` still
  overrides. Not Off by default, because the reload click and the continue countdown use the same speakers.
  Checked: window runs with `--set gun_speaker=0` and `=2` differ by the full buzz (RMS about 2,200), the Audio
  page shows the row; the level doesn't touch the game (fingerprints equal at 0 and 256); clean boot
  A946DC8D0893D232 and autoplay F6DE8383EAE0219B (the 2026-11-28 commands, `--no-sound`) unchanged.
- The trigger (owner asked if it was "sensitive"): the game fires by itself while the trigger is held. Its
  sound command comes 3 frames after the press; the first bang 5-6 frames after it, then one every 6 frames
  (10 a second). Measured with taps: held 1 frame, no bang (only the buzz, started and stopped); 2-6 frames,
  one bang; 15 frames, three; 30, five or six. The arcade videos' shots are 95 ms apart, the same rate. A
  mouse click passes straight through (no pulse or minimum like the coin's), so a normal click is one shot.
- (The analysis of the stage's gunfire, kept for the record.) `BBUST2_LOGKEY=frame`, new, l7a1045.cpp: each
  voice started with its settings; `BBUST2_LOGREGS=from,to`: every register write, voice select and register
  read. Each of those shots keys one voice on
  ROM sample 0x25CA90 or 0x25DAD2 (alternating, each about 0xA60 bytes of a bright noise burst), step 0x924
  (25.2 kHz), panned as it goes; every other shot adds 0x25EB08 (longer, same step). End is 0xFFFFF0 on
  every sound effect: the sound program reads the position back (register 0) every update, about four per
  frame, and silences the voice itself (target 0, fast rate) once it passes the sample's real end. It runs its
  own volume envelope (hold 0x2E80 for about 6 frames, then a decay of x0.64 per update) and writes filter
  0x3FFF -> 0x7FF0 each update. All of this matches MAME's model of the chip; no wrong read or write found.
- Every effect, the shot included, is sent at level 0xFC to the delay ("echo") unit (register 7 = 0x6F..),
  which is not emulated (see "Known gaps wording, and the echo again").
- Measured (shots averaged, music under them subtracted): ours is a few dB duller above 4 kHz than the videos.
  Two candidates, neither documented: the chip's filter scale (0x7FF0 is the largest value the game ever writes,
  which MAME treats as a 7.3 kHz low-pass, and 0x3FFF, about 3.5 kHz, is in force for the shot's first frame),
  and the missing echo. Not changed yet: A/B clips for the owner in `work\gun_compare`.
  (Later: part of that may be the tripled effects below; the stage's gunfire itself was not tripled.)

## Bullet hits (and some other effects) played three times (2026-11-30, fixed)
- Report: the zombies' hit sounds don't sound like the videos. Each shot plays one sample chosen by what it hits:
  0x061431 (a miss: ricochet whine), 0x05D95D (a zombie), 0x05E645, 0x062B12; step 0x555, centred, no echo.
  Searching the owner's stage-1 video for every effect sample (normalised cross-correlation against the ROM,
  scratch scripts) finds 0x05D95D 244 times, matching at about 0.7-0.8 even under the music. Ours matched at
  only 0.5-0.6 with every other voice muted.
- Cause: the sound program starts an effect by setting up three voices identically (here 31, 25, then a free
  one found by reading voices' volumes), clearing each one's volume register with the "atomic" port (port 0xC
  with register 3 selected), and keys on only the last. Our port of MAME's chip only cleared the stored value,
  so the two voices never keyed on, still "keyed" from an earlier sound, restarted on the new start address
  and played it too, 0.6 and 1.3 ms apart: three copies at full volume, a comb filter (hollow) with three times
  the low end. A model of "three copies at 0/31/58 samples" matches ours at 0.86; on the arcade video it is
  worse than one copy for all 244 hits. Counted over 660 frames of firing (voices given the same start in
  the frame of a key-on): 0x05D95D and 0x05E645 always 3; 0x27B127 (frequent, stage) 1, 2 or 3; 0x02E2BE,
  0x0D6978, 0x2410E0 2; the rest (the ricochet, the stage's gunfire 0x25CA90...) 1.
- Fix, l7a1045.cpp `atomic_w`: clearing register 3 also does what writing 0 to it does (volume 0, key off).
  Checked: one hit alone now matches the ROM sample at 0.94 (was 0.62); the same sounds are keyed on, in the
  same numbers, as before; music-only stretches are unchanged and stretches with effects are 1-3 dB quieter;
  fingerprints unchanged, including with sound on (autoplay 6000 frames, tm_fp.nvram: 6D1C11DB45A5B730 both
  before and after). Clips in `work\gun_compare\hit_*.wav`.
- `BBUST2_SOLO=lo,hi` (new, l7a1045.cpp): only voices playing a sample that starts in lo..hi (hex) are heard.

## Sound against the arcade videos, the whole game (2026-12-01)
- The owner asked whether anything else in the sound is wrong. All headless (no sound on the PC): the whole
  game with `autoplay_long.txt` (160,000 frames, tm_fp.nvram, key-on and command logs), and each stage song
  alone (`BBUST2_SND_INJECT="100:01nn0040"`, frames 100-1390, nothing else playing), against the five videos.
- Music: speed and pitch match (stage 2's opening lines up section for section; pitch 0 cents off, score
  0.97). Tone, stage 2's music-only opening (the video's first second has beeps; leave it out): within about
  0.5 dB of the video from 60 Hz to 10 kHz, a few dB less above 10 kHz (the video's codec region). Tried as
  tests: linear or no interpolation (both further from the video than MAME's sinc above 8 kHz) and the filter
  jumping to its target (no change): nothing to change.
- Effects: every effect sample the game uses was searched for in the five videos (normalised
  cross-correlation, threshold 0.5). Nothing the videos play is missing from ours. Apparent mismatches are
  neighbouring samples in the ROM (a sample playing on into the next one matches the next one's start) and
  noise-like effects (the enemies' gunfire, 0x25CA90 and the 0x2A.... set) that can't be found even in our own
  recordings.
- Stereo: the stage 1 and stage 2 videos have one channel inverted (left/right correlation -0.5 and 0.0, more
  "side" than "middle" in the bass), a recording fault, so they say nothing about width. The final-stage video
  is normal: a little wider than ours (correlation 0.86 against 1.00), as the missing echo would make it.
- Balance: the zombie hit (fitted at each hit, one channel) against the music in music-only stretches, ours
  measured inside the game (the game sets the music lower than a song played alone: -2.6 dB on stage 2,
  -9.6 dB on stage 4): hit over music, video / ours: stage 2 +7.2 / +3.0 dB, stage 4 +15.5 / +13.2 dB. So our
  music may be 2-4 dB loud against the effects. Two short stretches, cause unknown: left as it is.
- The echo: no clean repeats show in the videos after the most common echoed effect (it is either smeared or
  too quiet under the music to measure this way); still not emulated.

## Measuring the echo from the ending video (2026-12-01)
- The sixth video (Ending / Credits, `Downloads\VidBee\Playlists\...`) plays BGM 10 from 44.9 s with no
  gameplay. New test switches: `BBUST2_SND_NOGAME=F` (sound.cpp: from frame F the game's own commands don't
  reach the board, so an injected song plays on alone) and `BBUST2_SENDS=file` (l7a1045.cpp: what the voices
  send to the delay unit, float32, one channel per upper nibble of the send destination). BGM 10 alone
  (inject at 100, NOGAME 95) lines up with the video to the sample for ours 8-38 s (video = ours + 43.2427 s,
  same clock); after that the video's song restarts at a break.
- The delay unit: at boot the sound program clears its RAM through voice 30 (type 0, frames 1-16); after that
  nothing per frame. Register A is 0x0000_0001_7FFE on every voice; sends use destination 0xF with upper
  nibbles 2, 4, 5, 6, 7, 8, A, D, E (BGM 10: 4, 6, A, E; stage 2: 2) and levels F1-FD.
- The arcade's response to our dry mix (Welch cross-spectrum / input spectrum, scratch `audit/identg.py`;
  checked: on our own audio it is a clean spike, and on our audio plus a made-up echo it finds the made-up
  taps): besides the direct sound, a repeat at about 27 ms (+0.43 of the direct in the left channel, -0.45 in
  the right: opposite polarity) and about 40 ms (+0.5 / +0.45), then a diffuse tail falling about 3.5 dB per
  50 ms, gone by about 200 ms. Fitted on one half and tested on the other, the 20-200 ms part raises the
  share of the arcade's sound explained in every case (0.13 -> 0.32, 0.19 -> 0.26, 0.26 -> 0.38,
  0.26 -> 0.37); beyond 200 ms adds nothing.
- Not settled: which send nibble gives which delay (the inputs are too alike to separate in this song), and
  stage 2's opening gives a blurrier response (a bump around 20-40 ms, weak direct path).
- Then, trying to build it (scratch `audit/echofit.py`, `echofit2.py`): a model of taps at about 27 and 37-40
  ms plus a decaying tail, fed with what the game actually sends to the delay unit (`BBUST2_SENDS`), explains
  **nothing** more of the arcade sound on held-out data (0.118 -> 0.112, 0.278 -> 0.276, 0.183 -> 0.175,
  0.278 -> 0.292). Fed with the whole dry mix instead, the same model does help (0.118 -> 0.155, 0.278 ->
  0.305, 0.183 -> 0.197, 0.278 -> 0.304). In BGM 10 most notes are not sent to the delay unit at all
  (1,729 key-ons with send 00@00 against about 1,350 sent), so the lingering sound follows all the music, not
  the part the game sends to the echo. With the videos' left/right channels barely alike for centred music
  (and inverted in two of them), the likeliest source is the room and microphone the videos were recorded
  with, not the chip. **Decision: no echo built**; measuring the chip's own delay needs a line-level
  recording of a real board. `BBUST2_SND_NOGAME` and `BBUST2_SENDS` stay as test switches.

## Most controllers through SDL2 (2026-12-01, 0.1.4)

The owner asked for broader controller support "like SDL2" (until now XInput only: Xbox-style pads).
- Taken from ReFury 0.1.4 (`D:\Fatal Fury Wild Ambition`, commit 8e36213), which did the same that day:
  `tools/install/sdl/` holds `SDL2.dll` (SDL 2.30.10, the official `SDL2-2.30.10-win32-x64.zip` from
  github.com/libsdl-org/SDL/releases; file version 2.30.10.0, md5 c94f13b9...), `gamecontrollerdb.txt`
  (github.com/mdqinc/SDL_GameControllerDB at 9d63598d, 2026-11-14; 586 Windows entries taken in) and
  `README-SDL.txt`, the same files as ReFury, ReBuriki and ReSho 64 (copied from ReFury, not downloaded again).
  Licences (zlib) in `licenses/`, listed in LICENSE.md. `make_package.py` ships the folder in the source;
  `build_from_rom.py` (`install`) copies the dll and the list next to the game; Uninstall deletes them
  (`setup_win32.c`'s file list, which ReFury missed). `build_recomp.ps1` copies them next to
  `recomp\bbust2.exe` (git-ignored there) so the dev build runs as installed.
- `fe_input.cpp`, "SDL (most controllers)": SDL2 is loaded at run time (`LoadLibrary` of `SDL2.dll` next to the
  exe, the ~30 functions used declared by hand), so the build needs no SDL headers or import library and the
  bundled clang builds it as before. Without the dll (or with `BBUST2_NO_SDL=1`) the old XInput code runs.
  Each pad is an SDL game controller copied each frame into the same `PadRaw` (XInput button bits, sticks,
  triggers), so bindings, schemes, stick acceleration, Back + Start and online play see nothing new. SDL's
  event queue is off (states read after `SDL_GameControllerUpdate`), background events on.
- Pads SDL has no entry for wait as plain joysticks until a button or hat is pressed, then get a plain mapping
  (b0-b3 A B X Y, b4/b5 bumpers, b6/b7 Back / Start, b8/b9 sticks, hat the D-pad, a0/a1 the stick). This PC's
  Keychron K10 HE keyboard and Keychron Link dongle each present a 16-button "gamepad": they wait, as intended.
- **Positions, not labels:** `SDL_GAMECONTROLLER_USE_BUTTON_LABELS=0`, so on Nintendo pads SDL's A is the bottom
  button (labelled B) like every other pad; the schemes keep fire etc. in the same place on every pad and
  controls.ini's `a b x y` stay positions (its header comment now says so).
- **Names as printed (new here):** `SDL_GameControllerGetType` gives each pad a style (`PAD_STYLE_*`: Xbox,
  PS3, PS4, PS5, Nintendo for Switch Pro / Joy-Cons). `pad_src_label(src, style)`: PlayStation L1 R1 L2 R2 L3
  R3, Share / Options (PS3 Select / Start, PS5 Create), the four symbols; Switch L R ZL ZR, − +, and the face
  letters by position (bottom B, right A, left Y, top X). Rows on the Controls page and the "added / taken
  off" messages use that player's pad; the menu's hints and LB / RB tab glyphs use the pad pressed last
  (`pad_menu_style`). `menu.cpp` draws the PlayStation symbols coloured on a dark round button and a Switch
  pad's letters plain (its buttons have no colours). Segoe UI has ○ □ but not ✕ △: the font atlas
  (`fe_ui_d3d11.cpp`) now draws any extra symbol the face lacks from Segoe UI Symbol, baseline-matched.
- On a Switch pad the menu's confirm is A (the right button) and back is B, as on a Switch
  (`pad_menu_ok_src` / `pad_menu_back_src`; the online-play dialogs too). Everywhere else A / Cross confirms.
- `BBUST2_PAD_STYLE=ps4|ps5|ps3|switch|xbox` (test switch) names every pad that way, for menu screenshots
  without the pad: checked PlayStation (L1 / R1 tabs, ✕ Select, ○ Back, OPTIONS Resume) and Switch (L / R,
  A Select, B Back, + Resume).
- Checked: `build_recomp.ps1 -Fast`; clean boot A946DC8D0893D232 and autoplay F6DE8383EAE0219B unchanged with
  SDL loaded (the commands: `--headless --no-sound --bios bios_us.bin --frames 3000 --nvram <copy of
  tm_bios_us.bin.nvram>`, and `--frames 8000 --nvram <copy of tm_fp.nvram> --input-script @autoplay.txt`; a
  0.1.3 build gave the same numbers). SDL saw this PC's Xbox Series X pad ("type 2"). netplay_test: all memory
  checks equal; its occasional FAIL is the end-of-run race (one copy sees the other leave on frame 1998-1999,
  outside the test's last-frame allowance), with or without SDL. Setup (`make_package.py`, then a silent
  install) put both files next to the game, the installed game logged "controllers via SDL", and Uninstall
  removed them.
- **Not tested with real non-Xbox pads** (none here): a DualShock 4 / DualSense, a Switch Pro, an 8BitDo, an
  arcade stick and a pad not in the list (button press to claim it, then remapping).

## Slow Enhanced mode on weak graphics (2026-12-03, 0.1.4)
- Ported from ReFury (`D:\Fatal Fury Wild Ambition`, NOTES "2026-12-03: slow Enhanced mode on weak graphics"),
  after a Quiver review of ReSho 64 (same renderer): "very slow on Steamdeck OLED" in Enhanced, even turned down.
  Here too: every quality drew with 4x MSAA, the smallest preset (2x = 1024 lines) is more than the Deck's 800
  lines, Auto was only the window's size although the menu promised it stepped down, and the software
  rasteriser (video3d drawShaded) still drew every 3D frame into the 512x512 buffer nobody looked at.
- **Low 1x** preset: 512 lines, no anti-aliasing; stored as quality=6 (QUALITY_LOW) so older settings.ini files
  keep their choice; the menu lists it second (menu.cpp k_quality_order).
- **Auto steps down** (hd3d.cpp auto_step_tick): D3D11 timestamp queries around the renderer (a ring of 4,
  never waited on). Every 2 s after a 1 s settle: card time over 12.5 ms, or over 8 ms with 6+ of 120 frames
  late, steps 4x AA -> 2x -> none -> 3/4 -> 1/2 of the resolution (never below 512 lines); without timestamps,
  12+ late frames alone. Never steps back up while running; out of video memory in Auto also steps down.
- **No software 3D while Enhanced draws the picture** (video3d_set_software, decided at the end of video_frame
  for the next frame). Unlike ReFury, this game's picture uses the 3D drawn during the same frame (no one-frame
  copy), so video_frame takes `g_picture_has_3d` from the flag in force while the frame was drawn; just after F9
  to Original, that one frame is still drawn by the high-resolution renderer (fe_d3d11, video_picture_has_3d).
  Headless runs, `--dump-dir` runs, Original graphics and a frame after Enhanced failed still draw it. Nothing
  else reads that buffer: the guns aim by position, and the menu picture is made headless.
- **Log lines** (fe_window.cpp): "system: Windows | Proton / Wine, processor, threads" at start; every 10 s of
  play "[perf] fps, late, game ms, drawing ms, graphics card ms, Enhanced size / AA / quality / filter / shape".
  advapi32 added to both link lines (RegGetValueA). README: "The game runs slowly" and "Steam Deck and Linux".
- Tested: fingerprints unchanged (clean boot A946DC8D0893D232, autoplay F6DE8383EAE0219B); windowed, silent,
  `BBUST2_FORCE_WARP=1` (Windows' software renderer as a weak card), Auto in the biggest window: 4x -> 2x after
  "the graphics card needed 13.4 ms a frame"; F9 at frame 2560 with every frame saved: all eight frames around
  the switch have their 3D; Low: "Enhanced 512x512, 1x anti-aliasing", card 0.6 ms. Not tested on a Deck.
- **Graphics card changes at once** (also from ReFury, same day): fe_window.cpp `switch_gpu()`, called from
  present() when the setting differs from `g_gpu_in_use`: d3d_shutdown, d3d_init on the chosen card (the
  renderers rebuild on the new device by themselves, as after a lost device); if it can't start, the card
  before is started again, the setting goes back and a toast says so; then pacing again and exclusive full
  screen reclaimed. `g_shown` moved up for the test hook `BBUST2_GPU_AT="frame:card,..."`. Menu help: "Changes
  straight away." Tested on the owner's PC (RTX 5070 Ti, UHD 770), silent window, every frame saved: 5070 Ti ->
  UHD 770 -> automatic (5070 Ti) -> UHD 770 in the intro, the frames around each switch whole; the longest
  pause about 0.19 s. Fingerprints unchanged.

## Save states in files, 8 slots with pictures (2026-12-04, next version)
- Copied from ReFury 0.1.6 + 0.1.7 (`D:\Fatal Fury Wild Ambition\NOTES.md`, "0.1.6, save states in files" and
  "0.1.7, save state buttons can be changed"; design in `D:\Recomp Shared\TRACKER.md` section 2). The owner said
  go on 2026-12-04.
- What the player gets: the menu's **SAVES** page (between Game and Online: 4 x 2 cards with picture, slot,
  date; Enter / A load, F5 / X save here, Delete / Y delete, a second press before replacing or deleting; mouse:
  click a slot, then a hint). From the game: F5 quick save, F8 quick load, F6 / F7 choose the slot, F4 undo the
  last load (again: put it back), F1 the SAVES page; on a pad Back + RB / LB / D-left / D-right / LT / Y.
  All changeable in Controls > Show: Save states (a Hold button row: Back, Start, LS, RS). While the hold button
  is down the game doesn't see it or its partner buttons; let go alone, the game gets a 3-frame press (a coin).
  Off in online play. Files in `saves\` next to the exe; Uninstall keeps them unless settings are deleted.
- Engine (`runtime/savefile.cpp`, as ReFury): the native stack from `run_game()`'s frame down plus the
  registers, plus the whole machine (savestate_machine); on load, every 8-byte word pointing into the old stack
  or memory regions is moved by the same distance, then RtlRestoreContext. Linked without ASLR
  (`-Wl,--disable-dynamicbase` in build_recomp.ps1 and Setup's build_from_rom.py). Differences here:
  - main.cpp: a noinline `run_game()` calls `savefile_set_stack_top` (this game's netplay saves only at the
    WAIT_SP wait point, with no native stack, so savefile keeps its own stack top), then func_80008000.
  - hw.cpp `add_region` takes its memory from `pagestate_alloc_plain` (fixed addresses from 0x10000000000,
    pagestate.cpp `place`) instead of calloc, so the regions sit at the same place every run.
  - sound.cpp: on load the L7A1045 keeps this run's ROM / RAM buffers and DRQ handler
    (`L7A1045::keep_buffers`), and the V53's fast memory pointer is set again.
  - A save made by another program image (base moved) is refused: "This save can't be loaded here".
  - The file records a hash of the program's code: any rebuild or update shows older saves as "Older version:
    can't load" (dimmed, with their picture).
- Test hooks: `BBUST2_STATEFILE="save:N:path;load:N:path"` at the end of frame N; `BBUST2_STACK_SHIFT=n`,
  `BBUST2_ARENA_SHIFT=n` move the stack / memory to prove the fix-up.
- Tested (silent): saves at 10 places from frame 500 to 7333, each loaded in a fresh run normally, with the stack
  moved and with the memory moved: 30 of 30 identical to the uninterrupted run (F6DE8383EAE0219B at 8000). With
  sound: saved at 2500, loaded at frame 100 and 4000, both 6D1C11DB45A5B730. Netplay test PASS (40 ms, 3% lost,
  memory the same 49 of 49 times). Window, --test-keys: quick save, slot change, quick load, undo, F1; inside the
  SAVES page save here, load, then F4 undo ("Loaded (frame 1500)", then back to 1921). Screenshots of the SAVES
  page (keyboard and pad hints) and Controls > Save states. Fingerprints unchanged (A946DC8D0893D232,
  F6DE8383EAE0219B). Not tested: a real controller (the hold-button pairs).

## The new pause menu, design A (2026-12-04, next version)
- Copied from ReFury 0.1.8 (`D:\Fatal Fury Wild Ambition\NOTES.md`, "0.1.8, the new pause menu"; colours and art
  rules in `D:\Recomp Shared\TRACKER.md` section 3). Colours (product.h): strip purple 3A1258, accent slime green
  8FE826, its darker end 4F9E0A, ink on green 0D1A00, and MENU_SUBTITLE pale F3FFE0 for the line under PAUSE (the
  owner's pick, 2026-12-04). What was hard-coded gold in the menu is the accent now (`ACC(alpha)`); only the frame
  counter's "slow" colour stays gold.
- Sections down the left (ui.h UI_PAGE_*, the order changed): RESUME, SAVE STATES, PICTURE (was Display), SOUND
  (was Audio), CONTROLS, GAME, ONLINE, SYSTEM. --menu-test names: resume saves display (or picture) audio controls
  game online system. Drawing from ReFury: uip_skew, uip_art_toned and pixel-shader mode 4, fonts CAT / HUGE
  (italic) / ICON (the section symbols), glyph atlas 2048 x 2048. BB keeps its Segoe UI Symbol fallback for the
  PlayStation button symbols.
- **The mouse** (ReFury's menu has none; ours keeps it everywhere): a section's name is a button (RESUME goes
  straight back to the game), with a soft slanted glow under the pointer; rows, the arrows and sliders as before;
  every hint in the bar along the bottom is a button (Enter Select / Load, F5 Save here, Del Delete, Esc Back, Q
  and E change section, Tab Resume); slots on the SAVE STATES page; right click goes back, the wheel moves up and
  down. The bar says how the mouse works when there is room. Test hook: `--test-keys "N:click@x@y"` (also move,
  rclick, wheelup, wheeldown) at x, y in the menu's units (1080 tall).
- **The art in the strip is the game's logo** (the game has no character portraits). Setup's title run
  (`BBUST2_TITLE_ART`, video.cpp) now saves a second picture one frame after the title: `menu_logo.bmp`, the title
  logo's sprites alone on black (g_logo_only: no tilemaps, no 3D, sprites #128-130 and #135-137 only; #131-134 are
  the building behind the logo, a quarter of the screen each). Setup copies it next to the game and Uninstall
  removes it. The menu makes its black see-through (strength from the brightest colour, 14 to 44, as the mockups
  did), cuts it to the logo and draws it 430 wide at (10, 560), toned to the strip, 50%, cut off at the strip's
  edge. Without menu_logo.bmp (an install from before): the square round the logo cut from menu_art.bmp. The
  player's own menu_art.png still wins and is drawn tall, like ReFury's fighters.
- Narrow (4:3) windows: help text on up to three lines, the controller badges shrink to "P1 P2 P3", the QUICK
  tag moves onto the slot's picture and the date drops its time when a card is too narrow.
- Fixed in passing: Q / E (LB / RB) onto the save page read past its empty row list (now checks `n`).
- Tested (silent): every page photographed in a 4:3 window (keyboard and pad hints); the mouse: hover and click
  a section, the volume slider, Q, Save here and Load from the bar (saved and loaded slot 1), RESUME, the wheel,
  right click; E through all eight sections and back. Fingerprints unchanged (A946DC8D0893D232,
  F6DE8383EAE0219B). The logo picture made the way Setup does. Not tested: a 16:9 screen (4:3 windows only),
  Setup itself making menu_logo.bmp, a real controller.

## The menu in two steps, Quit box, four more options, Peek (2026-12-04, next version)
- Copied from ReFury 0.1.9 / 0.1.10 (`D:\Fatal Fury Wild Ambition\NOTES.md`, "0.1.9, the menu in two steps";
  agreed list in `D:\Recomp Shared\TRACKER.md` section 3b). Backup of menu.cpp before: work/menu_before_3b.cpp.
- **Sections** (ui.h UI_PAGE_*): RESUME (no page: while it is chosen the panel slides away so the paused game
  shows), SAVE STATES, PICTURE, SOUND, CONTROLS, SYSTEM (the old GAME page plus the operator menu, Pause in the
  background, Menu style, Menu mouse), ONLINE, QUIT (a box: Back to the game / Restart game / Quit to desktop,
  "Back" lit). The old SYSTEM page and its second Resume are gone.
- **Two steps** (menu.cpp, ReFury's logic from "// ---- state" to the end of ui_update): up / down choose a section
  with its page dimmed on the right; A / Enter / right goes in (the page lights up, the other sections fade);
  B / Esc comes back; B on the list resumes; Start / Tab resumes from anywhere. LB / RB (Q / E) still jump.
  **System > Menu style: Quick** is the old one-step way.
- **The mouse** stays as in design A but is now **System > Menu mouse**, **on by default** (owner, 2026-12-04:
  the players hold a mouse or a gun; the other games start it off). Off: no hover, no hit boxes, the pointer
  hidden over the menu. On: the pointer shows only while the menu is open and hides when the keys or a pad are
  used (fe_window.cpp pointer_wanted / video_pointer_refresh, WM_SETCURSOR). Clicking a section opens it,
  right click comes back, the middle button peeks. The mouse line in the hint bar shows only when it is on.
- **Picture > Screen filter preview card**: a slanted card showing the paused game close up through the filter
  (fe_d3d11.cpp draw_preview into d3d_preview_srv at the card's size from last frame; fe_ui_d3d11.cpp
  uip_preview, shader mode 5, texture t3). Under it: "Hold Y for full screen".
- **Sound > Sound in the background** (on by default; fe_window.cpp fe_volume) and **Sound > Sound output**
  (Automatic or a device by its full name; audio_out.cpp copied whole from ReFury, Core Audio names, switched at
  once; `sound_output = NAME` in settings.ini). **System > Pause in the background** (off by default): the game
  stands still while another window is in front (fe_present_frame, bg_pause); never online or in `--frames`
  test runs (fe.test_run).
- **Peek**: hold Y (P, or the middle button with Menu mouse) and the menu fades away to the paused game full
  size; a slanted tag at the top names the filter and fades after 1.5 s. Not on the Save states page (Y deletes).
- Menu tests: `--menu-test NAME[:pad]` where NAME is a page (resume saves display/picture audio/sound controls
  system online quit; "game" still means system), PAGE-list (choosing, page dimmed), quitbox, filter (the
  preview card), filter-peek, or PAGE@Row label (that row lit).
- Tested (silent): every page and state photographed at 16:9 and 4:3, keyboard and pad hints; a key run (list,
  SOUND, in, back, QUIT, box, Restart, Back, closed) and a mouse run (click a section, right click back, QUIT,
  the box's Back) both right. Fingerprints unchanged (A946DC8D0893D232, F6DE8383EAE0219B, with the
  tm_bios_us.bin.nvram and tm_fp.nvram copies: `--no-nvram` gives other numbers, and always did). Not tried: a
  real controller, Sound output and Pause in the background by hand.
- **Menu art**: the ROM has no character art (players are only guns; the results screens are scores only; the
  ending is a helicopter at sunrise, then text). Opening cut-scene frames 2400 / 2770 / 2960 and two bosses were
  drawn in the strip (work/art_candidates.png); the owner kept the logo (2026-12-04).
- README pictures (TRACKER 4b): paused at displayed frame 4800 of the free-play autoplay (tm_fp.nvram,
  autoplay.txt), 1600x900 windows, script work/readme/shots.sh.

## 0.1.6: save over a filled slot at once; "B reloads and bombs" checked (2026-12-04)
- Owner's choice "Never ask" (same as ReFury): the Save states page's X / F5 saves into a filled slot at once
  (menu.cpp saves_key: no 'X' arming; the "Press X again to replace" help line gone). Delete still asks.
  Tested: quick save into slot 1 at frame 2700, the page at 4800, one F5 press replaced it ("Saved (frame
  4800)", the card shows the new picture).
- Owner's report on an Xbox pad: B both bombs and reloads (the bullets refill). Checked: the Standard preset
  is A / RT fire, X / RB pump, B / LB bomb (fe_input.cpp k_presets); no controls.ini on the owner's install, so
  that preset; input.cpp sends B3 as bit 0x04 only (pump is 0x02). With a script pressing only p1b3 the game's
  memory shows none of the pump's changes (the pump's 0x80007C90-7CA7 bytes stay as with no press); the bomb
  count is **0x8019B753** (player 1; 2 -> 1), score 0x8019B744 (32-bit), life 0x8019B74D (50 full). Both the
  pump and the bomb play a long sound on the gun's own speaker (gun-speaker-only recordings, BBUST2_GUNSPK 0
  vs 256). Not found: the ammo counter. In scripted play the bullet icons never went down (tapping or holding
  the trigger, early or late in stage 1, 600 frames), so whether a bomb refills them could not be seen here;
  if it does, it is the game's own rule, since nothing else reaches the game. Work files: work/bombtest.

## Next
1. Real tests by a person: extra mice, a PC light gun, three controllers (now any kind: PlayStation, Switch,
   8BitDo, arcade sticks), online between two PCs.

## Menu style: Tabs, now the default (2026-12-04, 0.1.7)

A third choice in System > Menu style, and the default (the owner, same day: all five recomps), copied from ReFury's version (D:\Recomp Shared\tabs_menu\refury_tabs.diff) at the owner's request. It works exactly like Quick (two_step() is only style 0); only the drawing differs: a purple band across the top (PAUSE, the game's name, the PAUSED tag, the sections as tabs on a gliding green bar, Q/E or LB/RB at the ends, all clickable), no strip on the left, the panel lower with no title (the tab names it), the logo faint inside the panel (a player's own picture goes there too, tall), the preview card on the left up to 700 wide, and the save cards moved up. settings.cpp allows menu_style 0..2. Fingerprints unchanged (A946DC8D0893D232 / F6DE8383EAE0219B). Pictures in work/tabs (--set menu_style=2).
Default: settings_defaults sets menu_style = 2, and the ini key is now "pause_menu_style" (as ReFury's), so an old "menu_style = 0" line from earlier installs is ignored once and everyone starts on Tabs; Two steps and Quick can still be chosen. Checked: no settings.ini, and an old one with "menu_style = 0", both open in Tabs (work/tabs/fresh.png, old.png).
README for 0.1.7: the menu section is written for Tabs (tabs table, Two steps / Quick as the older choices); the menu pictures were retaken in Tabs (work/readme017/shots.sh; menu_list.png gave way to menu_tabs.png, hints.png is now two strips: keyboard, then controller).

## Music and Effects volume (2026-12-04, asked for in issue 1)
- Request (GitHub issue 1): the hit sounds are a little low and the music too loud; separate sliders for music
  and effects. (Our own measurement on 2026-12-01 had our music 2-4 dB loud against the effects, cause unknown.)
- The board has no such split: one L7A1045 plays both, and the sound program hands out all 32 voices as they come
  free (BBUST2_LOGKEY: a song alone keys on every voice from 1 to 31). The end marker doesn't tell them apart
  either (songs also use end 0xFFFFF0 and stop notes themselves).
- What does: the samples. Each song (BGM 0-10, commands 0x0100-0x010A; 0x010B on plays nothing; BGM 0, the story,
  added later: it was missed at first and would have followed Effects) played alone,
  4 minutes each (BBUST2_SND_INJECT, BBUST2_SND_NOGAME=95), logs every sample a song uses; anything else is an
  effect. tools/make_music_samples.py writes the list into recomp/runtime/l7a_music_samples.h, and
  l7a1045.cpp scales each voice's output to the PC's speakers by g_music_gain or g_effects_gain (Sound > Music,
  Sound > Effects, same curve as Volume). The gun-speaker sends are left out of that: they have their own slider. At 100 / 100 nothing changes (the gain is skipped).
- Song 2 (stage 1) plays the gunfire bursts 0x25CA90 / 0x25DAD2 / 0x25EB08 itself, with the same settings as
  the stage's gunfire: battle noise written into the song. They count as music.
  Checked: autoplay with the trigger never pressed keys them at the song's own rate (about 143 per 10 s, as the
  song alone), the same as with firing; the player's shots are the gun-speaker buzz 0x21AA4F and the hit sounds
  (0x05D95D, 0x061431, 0x05E645, 0x062B12), all effects.
- Checked: the list (229 samples for BGM 1-10, 241 with BGM 0) is the same after 100 s and after 4 minutes of each song. A recording with
  Music 0 plus one with Effects 0 adds up to the normal one exactly (autoplay, 8000 frames: difference 0 in
  every sample). Fingerprints unchanged (A946DC8D0893D232 / F6DE8383EAE0219B). Windowed runs' fingerprints
  differ in their top 16 bits from run to run whatever the settings (they read the PC's clock).
- Not settled: an effect that happens to use a sample some song also uses follows the Music slider.
- Gun speaker is now a slider too (owner: "separate all the sounds"): settings gun_speaker 0-100, ini key
  gun_speaker_volume, gain = v*v*256/10000, so 50% is 64 (the old Quiet, still the default) and 100% is 256 (the
  old Full). An old "gun_speaker = 0/1/2" line is read as 0 / 50 / 100 (settings_set). Checked with recordings:
  the default is exactly as before, and the old Full equals 100%. Fingerprints unchanged.

## Picture > Sides: Black, Blurred picture, Bezel art (2026-12-04)
- The owner asked for the black bars beside the 4:3 picture to be fillable, as ReFury and ReSho 64 do ("Sides on 4:3
  screens: Black / Blurred picture"), plus the bezel from jackiebrown098's patch (GitHub issue 4).
- settings `sides` (0-2, default 0 Black), menu row "Sides" under Picture shape, hidden when stretched.
  fe_d3d11.cpp `draw_sides`, after the picture and before the light-gun border: both fills are drawn with a
  scissor over the four margins only, so nothing is drawn over the game's picture and aiming is untouched.
- Blurred picture: ReFury's way (the picture stretched over the screen, blurred and darkened) left a plaid
  pattern here (49 taps 30 pixels apart). So the picture is first shrunk into a 32x28 target (blurred while
  shrinking, taps 10 pixels apart), and that is blurred over the sides one of its pixels per tap: a smooth glow
  in the screen's colours. Darkened by 0.45 (ReFury's 0.7 was nearly black on this game's dark stages). With
  the high-resolution renderer the drawn picture is copied out first (as the screen filters do).
- Bezel art: bezel.png or bezel.jpg next to the exe, read with the menu art's loader (premultiplied, so over
  black it needs no blending), stretched over the screen, drawn in the margins (as the contributor's patch did).
  No file: black, and the log says so. GDI fallback: black always.
- Checked: pictures of all three in play (work/sides, a test bezel of our own, removed afterwards); fingerprints
  unchanged.

## "Hit sounds sometimes missing" (GitHub issue 1, 2026-12-04): the game's own sound program
- autoplay_long.txt, 30,000 frames, three players firing (BBUST2_SNDCMDS + BBUST2_LOGKEY). The hit sounds are
  sound commands 0x201E (a miss, ricochet 0x061431), 0x201C (a zombie, 0x05D95D), 0x201D (0x05E645) and 0x2020
  (0x062B12), keyed on in the same frame as the command almost always. Of 3,445 such requests, 19 never played
  (0.55%): none in the first 25,000 frames bar 2, 17 in frames 25,000-30,000 (a boss with BGM 1, about 2%).
- Not the handoff: `BBUST2_LOGLOST=1` (new, sound.cpp) logs a command sent before the board read the one before
  it: none. Not the chip being full: at a lost hit the program's volume reads found ten or more silent voices.
  The program got the command and never set the sample up (no write of its start address).
- Nearly every lost hit comes 10-30 frames after commands 0x20A9 and 0x20C1 (both start sample 0x0E39E0; 0x20A9
  also the gun buzz 0x21AA4F), but only 2-3% of hits in that window are lost. So it is the sound driver's own
  rule for how many effects it plays at once in busy moments, most likely as on the cabinet. Left as it is; the
  arcade videos can't settle it (they don't show how many hits were asked for).
- **Corrected 2026-12-05:** the 19 above came from matching each request to any key-on of its sample nearby.
  Matching one key-on to one request (work/hits, same logs) gives 177 of 3,445 never played (5%), nearly all
  after frame 19,000 (the busy later stages). Sound > Every hit plays (below) fills them in.
- **Corrected again 2026-12-05 (evening):** not the arcade's rule after all, but voices that never came free
  here; see "Sounds cut off when busy" below. With that fixed, none are skipped.

## Show crosshairs, and light-gun outputs for recoil (2026-12-04, from GitHub issue 4)

Both from jackiebrown098's contribution (issue 4), rewritten here; their Apply-Patch script was not run and their
bezel picture is not shipped.

**Controls > Show crosshairs** (settings show_crosshairs, default on). Off, video.cpp skips the sight sprites:
ctl 00700011 (one 2x2 tile), palette word 000D0000, graphic 3182A2/AA (blue, P3), B2/BA (red, P1), C2/CA
(yellow, P2), two per player (normal and flashing). The contributor's list had only A2/AA/B2, which left player
2's yellow sight; the six come from BBUST2_SPRITES dumps every 10 frames of a whole autoplay run (slots 128-147).
Checked with --shot-every pictures, on and off, Enhanced and Original: only the sights go.

**Controls > Light-gun outputs** (settings gun_outputs, default off): frontend/fe_gun_outputs.cpp, called from
one_frame. MAME's network outputs on 127.0.0.1:8000 for Hook of the Reaper: mame_start = bbust2, pause, then
MSOP_Pn_Recoil / Damage / Ammo / Life for P1-P3, mame_stop when turned off or on exit. The port is opened when
the setting goes on and closed when it goes off; if it can't be opened (another program has it), it is tried
again only after turning the setting off and on.
- RAM per player (stride 0x60): life 0x19B74D (50 full), ammo 0x19B75F, game on when 0x1844F3 != 0. Player 3
  at +0xC0 checked: its life drops and refills on an autoplay run like the others.
- Shots. Ammo is 100 and stays 100 when the trigger is tapped; held, the game fires every 6 frames and ammo
  dips to 99 for one frame per shot. The first shot of each press shows instead as 0x19B793 (+0x60 per player)
  going 0 -> 1. The contributor watched only the ammo, so taps gave no recoil; now either counts.
  The contributor's "reloaded: drop the waiting shot" rule cancelled every other held shot (the ammo bouncing
  back to 100 looked like a reload) and is gone; pulses are 40 ms, at least 80 ms apart (GetTickCount64 ticks
  in ~16 ms, and held fire is 100 ms).
- Test (silent, windowed, a Python client on the port): autoplay taps, 89 pulses for each player; P1 holding
  the trigger frames 3000-3600, a pulse every 0.10 s; setting off, the port never opens. Damage pulses and
  life values arrive for all three. Trace: BBUST2_GUN_OUTPUT_TRACE.
- Fingerprints unchanged (headless runs don't call it).
- Hook of the Reaper game file: extras/hook_of_the_reaper/bbust2.txt, the contributor's two-player file with
  "Players 3" and a P3 block copied from P2 (also attached to the release). Not tried in Hook of the Reaper here.

## Every hit plays, cheats, the menu with game buttons, keys on other layouts (2026-12-05, TRACKER 6e/6f/6a/6b)

**Sound > Every hit plays** (settings every_hit, on by default; issue 1). l7a1045.cpp, end of file. Hit
requests (commands 201E/201C/201D/2020, sound.cpp calls L7A1045::hit_requested) wait 5 frames for a key-on of
their sample (061431 / 05D95D / 05E645 / 062B12; a real one starts within 4); the key-on answers the newest
waiting request. One that times out is played on one of 4 extra voices outside the chip. The sound program
moves a hit's volume and filter several times a frame and never keys it off (it fades it to 0 and reuses the
voice later), so the first voice of each hit is recorded: its state at key-on, then every register write (and
clear) with the output-sample time and the voice's register column after it, until it is silent (env 0, target
0), keyed off, reused (rekeyed / Start written) or 3 s. A complete one replaces an earlier cut-short one. The
extra voice replays it through the same register code (apply_voice_reg, now shared with voiceregs_w) and the
same sample maths (step_voice). Kept in static storage (L7A1045::hits()), not in the object, so save states and
their size are unchanged and the V53 can't see the voices.
- Checks (autoplay_long.txt, 26,000 frames, --wav, silent): option off = the WAV before the change, byte for
  byte. On: 51 hits filled in (BBUST2_LOGHITS=1 lists them); the WAVs differ only in 36 stretches, each a
  filled-in hit. A filled-in ricochet against a real one (BBUST2_SOLO=061431,061431): same peak (5537), shape
  correlation 0.97, level within 4%. They play 83 ms late, as they can only be known to be missing then.
- (WAV time = frame time + about 37 frames: the WAV starts when the sound board does.)

**Cheats** (System page, off; issue 5). cheats.cpp, called from hw_events just before the vblank interrupt,
off in online play. Life 0x19B74D + n*0x60 back to 50; bombs 0x19B753 + n*0x60 kept at >= 3 (P1 3 -> 2 on a
bomb, 2 -> 3 on a pickup); credits 0x184589 kept at >= 9. Found with BBUST2_RAMDUMP (RAM to ram_<frame>.bin)
around autoplay's bomb presses and three coins on a fresh nvram (0, 1, 2, 3: one address). Tested: life stays
50 and bombs 3 through autoplay; with free play off and no coin, Start began a game. No ammo cheat: the normal
gun's count dips for one frame per shot and is back at 100 at once. MAME's own cheat file isn't read or shipped.

**System > Game buttons in the menu** (settings menu_game_buttons, on). fe_menu_host.cpp: a key that isn't
already a menu key and is a player's game key: directions move, trigger OK, pump Back, bomb next tab (Start and
coin nothing: Start would also join a player as the game resumes). So Q (P2 bomb) stays previous tab and S (P2
pump) stays "save here". Pads: the players' own trigger / pump / bomb buttons, leaving out those the menu
already uses (A, B, X, Y, LB, RB, Start, Back, D-pad), so RT (Standard fire) now chooses. Made to match ReFury's
game_key_in_menu / game_pad_in_menu (same row name, ini key, "the menu's own keys win", pad directions on
spare buttons move too); the differences are the game's: three buttons, so the bomb is the one "next
section", and Start does nothing (ReFury: Start closes the menu). Guns: trigger = click
= choose and pump = right click = back already. Tested with --test-keys and --shot-every 13 (menu pictures
are numbered by displayed frame while paused): C changed tab, F moved down, Z switched the row, X resumed.

**Keys on other layouts** (issue 6). Bindings are Windows virtual-key codes, read with GetAsyncKeyState: the
character a layout gives a key, not its place. Start and coin could already be changed per player (Controls >
Show: Cabinet ...). The default Start and coin keys (1-3, 5-7) are now taken from the top row's scan codes
(MapVirtualKeyW 02-0A), so they are the keys in those places on any layout (unchanged on US / UK QWERTY,
QWERTZ and AZERTY, where those keys are VK 1-9). Symbol keys (VK_OEM_*) are shown with the character on the
player's own keyboard (MapVirtualKeyW VK_TO_CHAR), not the US one.

## Coin + Start opens the menu (2026-12-05, TRACKER 6h)

For arcade cabinets whose encoders send only the game keys (no Esc or Tab): on the keyboard, a player's Coin +
Start together opens the pause menu, for all three players. Matched to ReFury (fe_input.cpp coin_start_chord):
- The coin key reaches the game when it is let go (a 3-frame pulse, as Back alone on a pad), unless Start came
  while it was down. Start goes through as usual except while the coin key is down.
- Both down: a request that menu_host_frame takes (menu_toggle, logged "menu: opened by Coin + Start"); both keys
  are then hidden from the game until both are let go, so no player joins as the menu opens or closes.
- Inside the menu Start and coin keys do nothing (Game buttons in the menu leaves them out), so the chord's own
  key-downs can't close the menu it just opened.
- Only the keyboard; pads have Back + Start, and the mice's side buttons are unchanged.
- Known: Start pressed *before* the coin key reaches the game for those frames, as in ReFury.

Tests: BBUST2_FAKEKEY="VK[:FROM-TO],..." holds keys (hex VK, frames of fe_read_host) and logs Start / coin as the
game gets them; credits and game-on read with BBUST2_RAMDUMP. Note: with tm_fp.nvram (free play) a game starts
only on a second Start press (pressed, let go, pressed); one long press doesn't. Runs in work/chord (run.sh):
coin alone adds a credit (0 -> 1, the pulse at release); coin then Start (Start tapped twice), Start then coin,
P2's and P3's own keys, and keys still held after the menu closes: menu opens, no credit, no game (B, G, H give
the same fingerprint); after a chord, Start still starts a game; Start / coin / other players' keys pressed in the
open menu leave it open (same fingerprint as without them). Windowed runs need a --test-keys entry, or Pause in
the background stops them when the window isn't in front. Clean boot and autoplay fingerprints unchanged
(A946DC8D0893D232 / F6DE8383EAE0219B). Not tried on a real cabinet encoder.

## Sounds cut off when busy: voices that never came free (GitHub issue 1, 2026-12-05)

After 0.1.10 the reporter said sounds were "still cut off when it gets busy". Every hit plays only filled in
hits that never started; this was sounds started and then stopped early.
- Measured (BBUST2_LOGSTEAL, l7a1045.cpp: at each key-on, what the voice was still playing): over autoplay_long
  (30,000 frames) 1,100 of 3,269 hit key-ons had their voice taken while still loud, many within 35 ms.
- Why (BBUST2_LOGPC, BBUST2_SNDDUMP, BBUST2_PCHIT in sound.cpp: the V53 address at chip accesses, the sound RAM,
  and a line per write from given addresses; driver in bank 0x1F): the driver keeps a table of its 32 voices
  (segment 0x399, 0x1502 + n * 0x17E; +0xEA state, 0 = free; +0xF group). A voice is freed only after the address
  it reads back (register 0) has passed the sample's end (0x9FE7), then faded to 0 (target 0 / step FA24, state
  4, then 0). For a hit it sets up two or three voices and keys on only the last; the others are silenced by
  clearing their volume (port C), which since 2026-11-30 also keys them off here (the fix for doubled, hollow
  hits). A voice not keyed on didn't run at all here, so their addresses stayed at the start and they were never
  freed: at frame 11,050 all 31 were "busy", nine of them silent and unmoving for minutes, and the driver's
  steal routine (0xE153-0xE2E9: lowest priority, quietest, oldest) took voices that were still playing.
- Fix: a voice that isn't keyed on still runs, silently (L7A1045::run_silent: its address, volume envelope and
  filter envelope move on as when playing; no sound). The spare voices stay silent (one key-on per hit request:
  3,446 for 3,445), so the hollow-hit fix holds. BBUST2_FROZEN_VOICES=1 gives the old behaviour for comparison.
- Result, autoplay_long 30,000 frames: hits cut off while loud 1,100 -> 244 (under 100 ms old: 575 -> 111); hit
  key-ons 3,269 -> 3,446, and Every hit plays now has nothing to fill in (177 -> 0): the "hits the arcade's own
  program skipped" (NOTES above) were this fault, not the arcade. The remaining cut-offs are mostly music notes the
  song itself plays again on the same voice (every ~185 ms). WAV, 12,000 frames: about 13% louder overall (more
  sounds play to the end), no clipping. Fingerprints unchanged (A946DC8D0893D232 / F6DE8383EAE0219B).
- Not compared against the arcade videos for this; not heard by a person.

## Mounted guns (GitHub issue 7, 2026-12-12)

Issue 7 asked for "Mounted Guns (Windows Calibrated)". A YouTube short shows someone's own modified build with
Controls > Show: Mounted guns, Gun type: Mounted gun, Mounted device: Mounted gun 1 / 2, reverse axis, and the
recoil no longer firing during the attract demo; their download link is dead and we never had their code. Built
from that description (owner, 2026-12-11), not from their code.

- fe_mounted.cpp: per player (settings gun_type, mount_dev, mount_axes, mount_flip_x/y, mount_cal, mount_fire ...
  mount_start; settings.ini p1_gun_type, p1_mounted_*): the chosen joystick's two axes (pair 0 = axes 1 and 2 ...)
  put the sight at that place every frame (FeGun.has_pos, after the mice, so it wins). Uncalibrated, the whole
  axis is the whole picture; Calibrate takes the reading at the picture's top-left and bottom-right corners
  (trigger pulls; the menu closes for it; opening the menu stops it).
- fe_input.cpp joy_count / joy_name / joy_read: any SDL joystick in SDL's order (index 0 = "Mounted gun 1"), raw
  axes +32768 -> 0-65535, buttons 1-32 as bits. A joystick some player has as their mounted gun is not opened
  as a controller (or is closed as one), so its buttons and axes don't also drive a controller slot.
- Windows calibration (joy.cpl) reaches SDL only through its DirectInput path; the in-game Calibrate covers
  everything else.
- Attract demo: 0x18457F is 1 while the demo plays and 0 in a real game (attract run, 1P game, 3P autoplay of
  30,000 frames). fe_gun_outputs.cpp sends no recoil or damage then; ammo and life still go to gun displays.
- Tests (silent): BBUST2_TEST_JOY="F:I:x,y,buttons;..." makes up joystick I's reading from frame F (never the
  PC's own devices while set); BBUST2_TEST_CALIBRATE=N starts calibrating player N; BBUST2_CTL_VIEW=4 opens
  Controls on Mounted guns for --menu-test pictures. Results: the game's gun ADC at 25% / 75% is 192 / 64 for X
  and 168 / 56 for Y (centre 128 / 112), Reverse X swaps only X, a calibrated top-left corner equals a gun at the
  very corner, the trigger fires (ammo 100 -> 84), the gun's Start button starts a game, demo with the trigger
  held: ammo counts, 0 recoil, 0 damage; real game: recoil fires. On this PC the Keychron keyboard's gamepad
  ("Keychron Link", 6 axes, 16 buttons) read as Mounted gun 1 and stayed out of the controllers. Fingerprints
  unchanged (A946DC8D0893D232 / F6DE8383EAE0219B). Not tried with a real mounted gun.

## Global VR Analog Guns, from the video modder's build (2026-12-12)

Brad-D, the author of the YouTube-short build, got back in touch and supplied his fix: his installed copy (based
on 0.1.6, no source). Credited in the README and release notes (owner, 2026-12-12).
Read without running it (llvm-objdump; it kept its symbols): work/modder/FINDINGS.md. What came over:

- Global VR Analog Gun (VID 04B4 / PID 6870) feedback through HID output reports of 9 bytes (report id first):
  recoil 02 01 01 00..., ammo 03 TT OO 00... (fe_mounted.cpp mounted_feedback_frame, on a thread of its own;
  hid.dll loaded at run time). Shots and ammo come from fe_gun_outputs.cpp, now worked out every frame whether or
  not Light-gun outputs is on: one kick per shot (our RAM-based shot detection, not his hook in func_80024174);
  ammo 16-bit at 0x19B75E + p*0x60, at most 99, 00 when not active or with unlimited ammo (0x19B640 & 0x10, or
  0x19B796/7 + p*0x60, his addresses, not checked further). None online; the display holds while paused.
- Devices remembered by their Windows path (SDL_JoystickPathForIndex; settings pN_mounted_path); a missing gun is
  never replaced by another device. Players set up in 0.1.12 get their path on the first good reading.
- Windows calibration: X and Y read through DirectInput (fe_dinput.cpp; dinput8.dll at run time, our own data
  format, range 0-65535, no dead zone), matched to SDL's device by DIPROP_GUIDANDPATH. Falls back to SDL's values.
- Steady aim (pN_mounted_steady 0-3: 0, 0.4 %, 1 %, 2 % of the picture; edges always reached).
- Global VR button layout (trigger 1, bomb 2, pump 3) set when the device is chosen or first bound, if the
  buttons were still the plain 1, 2, 3.
- Tests (silent): BBUST2_TEST_GLOBALVR (test guns count as Global VR; reports go to the log). Demo with the trigger
  held: 0 kicks, display 99 counting down; game: 17 kicks for 17 shots (100 -> 84 plus the first, free, shot);
  remembered path followed when the list order differs; a missing path gives no reading; steady Strong held a
  +-0.8 % jitter still (Off: ADC 128/126). This PC's Keychron gamepad was read through DirectInput and bound by
  path. Fingerprints unchanged. Not tried with a real Global VR gun.

## 2026-12-21: Setup tickbox and playing from the zips (done for all the recomps at once)

- **Apps & features tickbox** (ReSho64 #5): a third box in Setup's shortcut row, ticked by default; unticked =
  what `/noregister` does (no registry write). Uninstall.exe is now always copied into the game folder, and
  the uninstall also removes SDL2.dll and gamecontrollerdb.txt.
- **ROMs read from the player's zips** (ReSho64 #6): Setup copies the zips into `<dest>/roms` (`bbust2.zip`,
  `hng64.zip`) with `roms/zips.txt` (ROM file, zip copy, entry name, found by checksum) and removes the unpacked
  folders, but only after a short headless run from the zips passes. `runtime/romfs.cpp` (own zip + Deflate
  reader) reads a ROM file from disk if it exists, else from the zip. Install 116 -> 41 MB. Dumped frames
  600 / 1500 / 2999 identical to the unpacked run; update over an old install keeps settings; uninstall removes
  the copies.
