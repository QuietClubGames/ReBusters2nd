"""The names the installer and the installed game go by. The one place to change them
(with recomp/runtime/product.h, which holds the same names for the game itself).


Used by make_package.py (Setup.exe, README) and build_from_rom.py (the game's exe name and version details).
"""
PRODUCT = "ReBusters 2nd"                  # the PC version's own name (chosen by the owner, 2026-11-21): Setup title, shortcuts, install folder
FILE_NAME = "ReBusters2nd"                 # the same without the space, for file names (the exe, the Setup download)
GAME = "Beast Busters: Second Nightmare"   # the arcade game it runs
EXE = FILE_NAME + ".exe"
VERSION = "0.1.10"
PUBLISHER = "QuietClubGames"
DESCRIPTION = "%s (%s PC port)" % (PRODUCT, GAME)
COPYRIGHT = "%s code: see the licenses folder. %s is a trademark of its owners." % (PRODUCT, GAME)
