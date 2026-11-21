// Menu art. ReSho 64 built its fighters' illustrations here from the sprite ROMs; Beast Busters 2 has no such
// illustrations, so this list stays empty. Its pause menu shows the title screen instead: Setup runs the game
// once with BBUST2_TITLE_ART (video.cpp, "Menu art") and puts the picture next to the game as menu_art.bmp,
// which the menu loads like a picture of the player's own (fe_ui_d3d11.cpp). NOTES.md, "Menu art".
#include "menu_art.h"

namespace {
std::vector<MenuArt> g_art;
}

void menu_art_build(void) { g_art.clear(); }

const std::vector<MenuArt>& menu_art_all(void) { return g_art; }
