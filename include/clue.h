/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CLUE, a clue bottle's object: an LO that carries the number of its clue. PostClueLoad numbers it, SetCluebottleState marks the
   number found. C++ only. */
#ifndef SLY2_CLUE_H
#define SLY2_CLUE_H
#include "lo.h"

struct CLUE : LO {
    u8 unknown_0x50[0xB0];
    /* 0x100 */ s32 idClue;
};
#endif
