/* SPDX-License-Identifier: GPL-3.0-or-later */
/* FILESLOT, one of the 32 open files of the file I/O library of the SDK range (g_afileslot): sceRead, sceIoctl, sceClose, func_00237EA8 and
   func_00238528. C and C++. */
#ifndef SLY2_FILESLOT_H
#define SLY2_FILESLOT_H
#include "types.h"

struct FILESLOT {
    /* 0x0 */ s32 descriptor;
    /* 0x4 */ s32 state;
    /* 0x8 */ s32 field_0x8;
    /* 0xC */ s32 field_0xC;
};
#endif
