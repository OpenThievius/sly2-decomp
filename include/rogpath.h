/* SPDX-License-Identifier: GPL-3.0-or-later */
/* ROGPATHTABLES, the 0x134-byte .data object at 0x2C0AC4 (retail's label g_2c0ac4): the curve wrap length Obstacle_Init reads, 24 ints of per-slot
   values nothing reads by name yet, and the two 26-int rows func_001BEE10 reaches through the pointer table at 0x2C0BF8 (one row per ROGWINDOW,
   indexed by slot). One object because retail has no padding between them (separate arrays would be 8-aligned). C and C++. */
#ifndef SLY2_ROGPATH_H
#define SLY2_ROGPATH_H
#include "types.h"

struct ROGPATHTABLES {
    /* 0x00 */ f32 sWrap;          /* Obstacle_Init: added to and subtracted from a curve position to wrap it */
    /* 0x04 */ s32 field_0x4[24];
    /* 0x64 */ s32 arow[2][26];    /* func_001BEE10: the row of the window, indexed by slot */
};
#endif
