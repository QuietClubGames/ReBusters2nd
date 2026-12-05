// Cheats (System > Cheat: ...; GitHub issue 5): written into the game's memory once a frame, just before the
// game's frame interrupt, the way MAME's cheats work. Off in online play (both machines must stay the same).
//   infinite life     each player in the game: life (0x19B74D + n*0x60, 50 = full) put back to 50
//   infinite bombs    each player in the game: bombs (0x19B753 + n*0x60, 3 at the start) kept at 3 or more
//   infinite credits  credits (0x184589) kept at 9 or more
// A player is "in the game" while a game is on (0x1844F3 not 0) and their life isn't 0. Addresses: life from
// jackiebrown098 (issue 4); bombs and credits from RAM dumps (BBUST2_RAMDUMP) before and after a bomb or a coin.
// No ammo cheat: the normal gun never runs out (its count dips for a frame per shot and is back at once).
//
// Diagnostics (env BBUST2_RAMDUMP=frame,frame,...): main RAM written to ram_<frame>.bin, to find addresses.
#include "hw.h"
#include "netplay.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

int g_cheats;          // 1 infinite life, 2 infinite bombs, 4 infinite credits (fe_menu_host.cpp, System page)

void cheats_frame(void) {
    static const std::vector<unsigned> dump = [] {
        std::vector<unsigned> v;
        if (const char* e = getenv("BBUST2_RAMDUMP"))
            for (const char* p = e; *p;) { v.push_back((unsigned)atoi(p)); const char* c = strchr(p, ','); if (!c) break; p = c + 1; }
        return v;
    }();
    const uint32_t frame = hw_frame_number();
    if (g_cheats && !netplay_active()) {
        const bool game_on = hw_ram_byte(0x1844F3) != 0;
        for (int n = 0; n < 3 && game_on; n++) {
            const uint32_t life = 0x19B74D + n * 0x60, bombs = 0x19B753 + n * 0x60;
            if (hw_ram_byte(life) == 0) continue;
            if ((g_cheats & 1) && hw_ram_byte(life) < 50) hw_ram_write_byte(life, 50);
            if ((g_cheats & 2) && hw_ram_byte(bombs) < 3) hw_ram_write_byte(bombs, 3);
        }
        if ((g_cheats & 4) && hw_ram_byte(0x184589) < 9) hw_ram_write_byte(0x184589, 9);
    }
    for (unsigned f : dump)
        if (f == frame) {
            char name[32];
            snprintf(name, sizeof name, "ram_%u.bin", frame);
            if (FILE* fp = fopen(name, "wb")) {
                std::vector<uint8_t> b(0x01000000u);
                for (uint32_t a = 0; a < b.size(); a++) b[a] = hw_ram_byte(a);
                fwrite(b.data(), 1, b.size(), fp);
                fclose(fp);
            }
        }
}
