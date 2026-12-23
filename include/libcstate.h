/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The C library's per-program state that the pointer at 0x2C49D4 points to (retail's object at 0x2C46E8, 0x1E4 bytes): the error number
   first (func_00234580 passes its address to the number parser as the error slot), the three standard stream records after it, the
   locale name at 0x34 ("C"), and the random seed at 0x58 (rand reads and updates it; func_002401C8 returns the pointer). The
   rest is zero at start-up and nothing reads it by name yet. Names are ours. C and C++. */
#ifndef SLY2_LIBCSTATE_H
#define SLY2_LIBCSTATE_H
#include "types.h"
/* A block of registered exit handlers, the newest block first (func_00233828 runs them). */
typedef struct EXITBLOCK {
    struct EXITBLOCK *next;
    s32 count;
    void (*handlers[1])(void); /* as many as the block holds */
} EXITBLOCK;

typedef struct LIBCSTATE {
    s32 errorNumber;           /* 0x00, func_00234580 */
    void *apfile[3];           /* 0x04: the 0x58-byte records at 0x2C48CC, 0x2C4924 and 0x2C497C (zero until the library opens them) */
    u8 unknown_0x10[0x24];
    const char *pchzLocale;    /* 0x34: the "C" locale */
    u8 unknown_0x38[0x4];
    void (*cleanup)(struct LIBCSTATE *); /* 0x3C: func_00233828 (exit) calls it after the handlers */
    u8 unknown_0x40[0x18];
    s32 randomSeed;            /* 0x58, rand */
    u8 unknown_0x5C[0xEC];
    EXITBLOCK *exitBlocks;     /* 0x148, func_00233828 */
    u8 unknown_0x14C[0x98];
} LIBCSTATE;

/* LIBCDATA, the .data object at 0x2C46D8: the SDK's build stamp ("0813.0032") and the state above, at 0x10. */
typedef struct LIBCDATA {
    char chzBuild[12];
    char pad_0xC[4];
    LIBCSTATE libc;
} LIBCDATA;

#if defined(__mips__)
typedef char check_LIBCSTATE_size[(sizeof(LIBCSTATE) == 0x1E4) ? 1 : -1];
typedef char check_LIBCSTATE_cleanup[((uptr)&((LIBCSTATE *)0)->cleanup == 0x3C) ? 1 : -1];
typedef char check_LIBCSTATE_exitBlocks[((uptr)&((LIBCSTATE *)0)->exitBlocks == 0x148) ? 1 : -1];
typedef char check_LIBCDATA_size[(sizeof(LIBCDATA) == 0x1F4) ? 1 : -1];
#endif
#endif
