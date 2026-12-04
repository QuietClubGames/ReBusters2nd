// The names this PC version goes by, in one place. tools/install/product.py holds the same names for the
// installer; keep the two in step.
#pragma once

#define GAME_NAME      "Beast Busters: Second Nightmare" // the arcade game: window title, error boxes, file headers
#define GAME_NAME_CAPS "BEAST BUSTERS 2ND NIGHTMARE"     // the pause menu's heading
// The pause menu's colours (0xRRGGBBAA): the slanted strip on the left, the bright accent (its edge, the chosen
// section, values), the accent's darker end, and text drawn on the accent. Beast Busters: purple and slime green
// (the owner's choice, 2026-12-04; D:\Recomp Shared\TRACKER.md). MENU_SUBTITLE: the line under PAUSE (pale: red
// or green text on the purple was hard to read).
#define MENU_STRIP     0x3A1258FFu
#define MENU_ACCENT    0x8FE826FFu
#define MENU_ACCENT2   0x4F9E0AFFu
#define MENU_INK       0x0D1A00FFu
#define MENU_SUBTITLE  0xF3FFE0FFu
#define PRODUCT_NAME   "ReBusters 2nd"             // this PC version (its owner's choice, 2026-11-21)
#define ROM_SET        "bbust2"                    // the MAME set, and the folder its ROMs sit in under roms/
#define LOG_NAME       "bbust2.log"                // next to the exe; the run before is kept as LOG_OLD_NAME
#define LOG_OLD_NAME   "bbust2.old.log"
