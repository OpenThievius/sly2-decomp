/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SMP, how fast a value closes in on its goal (Sly 1's name; the P3SMP of GSmooth, RadSmooth and AccelSoTowardMatSmooth): full speed far from
   the goal, slowing down over the last dtFast seconds. A CRef can box one (TAGK_Smp, 12 bytes). C and C++. */
#ifndef SLY2_SMP_H
#define SLY2_SMP_H
#include "types.h"

struct SMP {
    /* 0x0 */ f32 svFast; /* the speed limit */
    /* 0x4 */ f32 svSlow; /* the speed at the goal: AccelSoTowardMatSmooth brakes at (svFast - svSlow) / dtFast */
    /* 0x8 */ f32 dtFast;
};

#if defined(__mips__)
typedef char check_SMP_size[(sizeof(struct SMP) == 0xC) ? 1 : -1];
#endif
#endif
