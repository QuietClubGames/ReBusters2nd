// Hand-written replacements for functions that use CPU control instructions.
// N64Recomp skips these (see [patches] ignored in bbust2.toml), so the runtime provides them
// (runtime/kernel.cpp). tools/find_kernel_funcs.py lists which functions need this.
#ifndef BBUST2_KERNEL_H
#define BBUST2_KERNEL_H

#include "recomp.h"

#ifdef __cplusplus
extern "C" {
#endif

// Game code
void func_8000AA10(uint8_t* rdram, recomp_context* ctx); // write a TLB entry
void func_8000AAE0(uint8_t* rdram, recomp_context* ctx); // random number generator (cycle counter)
void func_8000EC90(uint8_t* rdram, recomp_context* ctx); // FPU control + cache mode
void func_8000ED90(uint8_t* rdram, recomp_context* ctx); // invalidate caches + cache mode
void func_8000EE90(uint8_t* rdram, recomp_context* ctx); // invalidate the data cache
void func_8000EF90(uint8_t* rdram, recomp_context* ctx); // cache operation on one line
void func_8000F090(uint8_t* rdram, recomp_context* ctx); // cache mode + invalidate a data cache range
void func_8000F190(uint8_t* rdram, recomp_context* ctx); // fatal-exception path
void func_80079B68(uint8_t* rdram, recomp_context* ctx); // "test menu" watcher task (EXIT = power-on reset)
void func_800793A0(uint8_t* rdram, recomp_context* ctx); // (recompiled) switch the main task, used by the above
void func_8000F890(uint8_t* rdram, recomp_context* ctx); // interrupt dispatcher (recompiled; called by hw.cpp)

// BIOS service routines
void func_9FC08100(uint8_t* rdram, recomp_context* ctx); // write a TLB entry
void func_9FC09300(uint8_t* rdram, recomp_context* ctx); // cache mode + TLB setup + fb control
void func_9FC09B04(uint8_t* rdram, recomp_context* ctx); // set cache mode
void func_9FC09B24(uint8_t* rdram, recomp_context* ctx); // flush caches + set cache mode

#ifdef __cplusplus
}
#endif

#endif
