/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CPROG, the progress bar of the loading screen: its constructor __5CProgP4RGBAN31, Begin__5CProg, End__5CProg and Draw__5CProg agree on
   the layout. C and C++. */
#ifndef SLY2_CPROG_H
#define SLY2_CPROG_H
#include "types.h"
#include "rgba.h"

struct CPROG {
    /* 0x00 */ s32 field_0x0;
    /* 0x04 */ s32 max;       /* Draw__5CProg: the width of the whole bar stands for it */
    /* 0x08 */ s32 total;
    /* 0x0C */ s32 remaining;
    /* 0x10 */ s8 field_0x10; /* Begin__5CProg and End__5CProg clear it */
    u8 unknown_0x11[0x3F];
    /* 0x50 */ s32 mode;      /* Draw__5CProg picks the colour of the remaining part by it: 0 and below, 1, above */
    /* 0x54 */ struct RGBA rgbaDone;
    /* 0x58 */ struct RGBA rgbaMode0;
    /* 0x5C */ struct RGBA rgbaMode1;
    /* 0x60 */ struct RGBA rgbaMode2;
};

/* Clears the counts of a progress bar; the colours stay. */
static inline void ClearProgress(struct CPROG *prog)
{
    prog->field_0x0 = 0;
    prog->mode = 0;
    prog->remaining = 0;
    prog->total = 0;
    prog->max = 0;
    prog->field_0x10 = 0;
}
#endif
