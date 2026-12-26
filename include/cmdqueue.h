/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CMDQUEUE, the object two script options add an entry to (func_001732E0 one of kind 0, func_00173358 one of kind 2), up to 0x80 of them.
   Its class is not recovered: only the list is known. C and C++. */
#ifndef SLY2_CMDQUEUE_H
#define SLY2_CMDQUEUE_H
#include "types.h"

struct CMDENTRY {
    /* 0x0 */ s32 kind;
    /* 0x4 */ s32 value; /* the option's value */
    u8 unknown_0x8[0x14];
};

struct CMDQUEUE {
    u8 unknown_0x0[0x50];
    /* 0x50 */ s32 count;
    /* 0x54 */ struct CMDENTRY *entries;
};
#endif
