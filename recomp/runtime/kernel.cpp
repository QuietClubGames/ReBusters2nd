// Hand-written versions of the functions that use CPU control instructions N64Recomp can't
// translate (listed as "ignored" in bbust2.toml). Each one mirrors the original MIPS code.
// Addresses are for Beast Busters: Second Nightmare (MAME set bbust2).
#include <cstdio>
#include "kernel.h"
#include "hw.h"
#include "netplay.h"
#include <cstring>
#include <cstdlib>

extern "C" {

// 8000AA10: write one TLB entry (the same routine as Buriki One's 800C5C90).
//   a0 = index, a1 = page mask, a2 = virtual address (EntryHi, masked to 0xFFFFE000),
//   a3 = physical address of the even page, [sp+0x10] = physical address of the odd page.
//   EntryLo = ((phys >> 6) & 0x07FFFFC0) + 0x17. Leaves t8, t9, a3 and t0 as the original does.
void func_8000AA10(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram;
    const uint32_t phys0 = (uint32_t)ctx->r7, phys1 = (uint32_t)MEM_W(0x10, ctx->r29);
    const uint32_t va = (uint32_t)ctx->r6 & 0xFFFFE000u;
    hw_tlb_write((uint32_t)ctx->r4, (uint32_t)ctx->r5, va, phys0 & 0xFFFFF000u, phys1 & 0xFFFFF000u);
    ctx->r24 = (gpr)(int32_t)va;
    ctx->r25 = 0x07FFFFC0;
    ctx->r7 = (gpr)(int32_t)(((phys0 >> 6) & 0x07FFFFC0u) + 0x17u);
    ctx->r8 = (gpr)(int32_t)(((phys1 >> 6) & 0x07FFFFC0u) + 0x17u);
}

// 8000AAE0: random number generator. Mixes the cycle counter into a 16-bit seed through a
// 256-byte table at 0x80089590 and returns the low byte.
void func_8000AAE0(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram;
    const uint32_t count = hw_cop0_count();
    ctx->r11 = (gpr)(int32_t)count;
    MEM_W(0x23C0, ctx->r28) = count;
    ctx->r3 = MEM_HU(0x23C4, ctx->r28);
    ctx->r2 = (gpr)(int32_t)(((uint32_t)ctx->r3 + count) & 0xFFu);
    ctx->r1 = (gpr)(int32_t)(0x80090000u + (uint32_t)ctx->r2);
    ctx->r2 = MEM_BU(-0x6A70, ctx->r1);
    ctx->r2 = ctx->r2 ^ ctx->r3;
    MEM_H(0x23C4, ctx->r28) = (uint16_t)ctx->r2;
    ctx->r2 = ctx->r2 & 0xFF;
}

// 8000EC90: FPU control = 0x01000000 (flush denormals to zero, round to nearest) and the cache mode
// in Config. The recompiled float code always rounds to nearest; caches don't exist. Nothing to do.
void func_8000EC90(uint8_t* rdram, recomp_context* ctx) { (void)rdram; (void)ctx; }

// 8000ED90: invalidate the instruction cache, set the cache mode, invalidate the data cache.
// Saves and restores t0-t2. Nothing to do.
void func_8000ED90(uint8_t* rdram, recomp_context* ctx) { (void)rdram; (void)ctx; }

// 8000EE90: invalidate the data cache (0x80000000-0x80001FFF, 16-byte lines). Saves and restores t0-t2.
void func_8000EE90(uint8_t* rdram, recomp_context* ctx) { (void)rdram; (void)ctx; }

// 8000EF90: invalidate the instruction cache through 0x80300000-0x80303FFF. Leaves t0 = t1 = 0x80304000,
// t2 = 0x20.
void func_8000EF90(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram;
    ctx->r8 = (gpr)(int32_t)0x80304000u;
    ctx->r9 = (gpr)(int32_t)0x80304000u;
    ctx->r10 = 0x20;
}

// 8000F090: set the cache mode and invalidate the data cache lines of 0x80380000-0x80381FFF.
// Leaves t0 = t1 = 0x80382000, t2 = 0x10.
void func_8000F090(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram;
    ctx->r8 = (gpr)(int32_t)0x80382000u;
    ctx->r9 = (gpr)(int32_t)0x80382000u;
    ctx->r10 = 0x10;
}

// 8000F190: the game's fatal-exception path (any exception other than an interrupt or a syscall).
// It saves every register, reads Cause/EPC and shows a register dump. In the recomp no CPU exception
// can happen, so reaching it means something went wrong.
void func_8000F190(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram;
    hw_fatal("the game called its crash handler (func_8000F190). ra=%08X sp=%08X",
             (uint32_t)ctx->r31, (uint32_t)ctx->r29);
}

// ---- BIOS service routines (BIOS 0x8000+, called through the RAM copy at 0x80004000) ----

// 9FC08100: write a TLB entry. a0 = virtual address (EntryHi), a1 = physical address of the
// even page (odd page = a1 + 16 MB), a2 = index, a3 = page mask.
//   EntryLo0 = (a1 >> 6) | 0x17 ; EntryLo1 = EntryLo0 + 0x40000
void func_9FC08100(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram;
    uint32_t phys0 = (uint32_t)ctx->r5 & ~0xFFFu;
    ctx->r8 = (gpr)(int32_t)(uint32_t)ctx->r4;      // leaves t0 = a0, as the original does
    ctx->r10 = 0x40000;                              // t2
    hw_tlb_write((uint32_t)ctx->r6, (uint32_t)ctx->r7, (uint32_t)ctx->r4, phys0, phys0 + 0x01000000u);
}

// 9FC09300: turn caches on (Config, no-op here), map 4 TLB pairs, then write the
// framebuffer control bytes at 0xD0000000 = 01, [2] = 00, [3] = 02. Returns via t1 = ra.
void func_9FC09300(uint8_t* rdram, recomp_context* ctx) {
    gpr ra = ctx->r31;
    ctx->r9 = ra;                                    // t1
    ctx->r23 = 8;                                    // s7
    struct { uint32_t va, pa, index; } maps[] = {
        {0xC0000000u, 0x20000000u, 0}, {0xD0000000u, 0x30000000u, 1},
        {0xE0000000u, 0x60000000u, 4}, {0x60000000u, 0xC0000000u, 7},
    };
    for (auto& m : maps) {
        ctx->r4 = (gpr)(int32_t)m.va; ctx->r5 = (gpr)(int32_t)m.pa;
        ctx->r6 = m.index;            ctx->r7 = 0x01FFE000;
        func_9FC08100(rdram, ctx);
    }
    ctx->r12 = 2; ctx->r10 = (gpr)(int32_t)0xD0000000u; ctx->r11 = 1;
    MEM_B(0, ctx->r10) = 1;
    MEM_B(2, ctx->r10) = 0;
    MEM_B(3, ctx->r10) = 2;
    ctx->r31 = ra;
}

// 9FC09B04: set the cache mode in Config. Caches don't exist in the recomp: nothing to do.
void func_9FC09B04(uint8_t* rdram, recomp_context* ctx) { (void)rdram; (void)ctx; }

// 9FC09B24: invalidate/write back both caches, set the cache mode. Nothing to do.
void func_9FC09B24(uint8_t* rdram, recomp_context* ctx) { (void)rdram; (void)ctx; }

} // extern "C"

// 80079B68: the "test menu" task in the game's main task list ("* MAIN *", set up by func_800130A0), run every
// frame of ordinary play. If the Test button has been pressed (gp + 0x2610 = 1, set by func_80022BD4 and
// cleared only by the power-on set-up func_8002224C) it starts the operator menu (func_800793A0 with the menu's
// set-up 0x80079B00). The menu replaces the main tasks while it is open; choosing EXIT brings them back, and as
// the flag is still set this task would start the menu straight away again: only a power-on clears it, so EXIT
// means "power the board on again". The first time the flag is seen the menu opens as before; when it is seen
// again (the menu was left) the board is restarted (hw_power_on_reset). NOTES.md "Leaving the operator menu".
// Its stack use (a 0x18-byte frame, ra stored at +0x10) and its two time steps (entry, branch target) are kept as
// the recompiled function's, so the machine runs exactly as before (the clean-boot fingerprint is unchanged).
void func_80079B68(uint8_t* rdram, recomp_context* ctx) {
    hw_on_function_entry(rdram, ctx, "func_80079B68");   // time advances as in the recompiled code: the entry...
    const uint8_t flag = MEM_BU(0x2610, ctx->r28);
    ctx->r29 -= 0x18;
    MEM_W(0x10, ctx->r29) = (int32_t)ctx->r31;
    ctx->r3 = flag;
    ctx->r2 = 1;
    if (flag == 1) {
        static uint32_t opened;       // frame the menu was started on
        if (opened && hw_frame_number() > opened + 30) hw_power_on_reset("the operator menu was left (EXIT)");
        if (!opened) opened = hw_frame_number();
        ctx->r4 = 0x80079B00;
        func_800793A0(rdram, ctx);
    }
    hw_on_label(rdram, ctx);                             // ...and the branch target at 0x80079B8C
    ctx->r31 = (gpr)(int32_t)MEM_W(0x10, ctx->r29);
    ctx->r29 += 0x18;
}
