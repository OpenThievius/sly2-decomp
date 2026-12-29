/* SPDX-License-Identifier: GPL-3.0-or-later */
/* BLENDENTRY, one of the eight 0x20-byte entries of a plain blend: BuildPlainBlend (0x1A0300) walks eight, reads paseg and stores vel (the
   change of position over the segment's length), then passes the entries to EnsureAsegBlendDynamic with stride 0x20 and count 8.
   LoadBentleyFromBrx fills paseg (g_asopropertyBentley); SLY::blendC (sly.h) holds eight as bytes. C and C++. */
#ifndef SLY2_BLENDENTRY_H
#define SLY2_BLENDENTRY_H
#include "types.h"

struct ASEG;

struct BLENDENTRY {
    /* 0x00 */ f32 weight; /* SolvePlainBlendWeights */
    /* 0x04 */ struct ASEG *paseg;
    u8 unknown_0x8[0x8];
    /* 0x10 */ QW vel;
};

#if defined(__mips__)
typedef char check_BLENDENTRY_size[(sizeof(struct BLENDENTRY) == 0x20) ? 1 : -1];
#endif
#endif
