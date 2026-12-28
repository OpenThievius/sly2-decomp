/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The places a search can look at, gathered around a guard: PickSearchPoints fills SEARCH and FAddSearchCand appends to it. Names ours.
   C++ only. */
#ifndef SLY2_GOALSEARCH_H
#define SLY2_GOALSEARCH_H
#include "types.h"

/* one candidate: where it is and its heading relative to the guard's own */
struct SEARCHCAND {
    /* 0x0 */ QW pos;
    /* 0x10 */ f32 rad;
    u8 unknown_0x14[0xC];
};

/* FAddSearchCand takes posCand, checks it against posOrigin and appends it to acand */
struct SEARCH {
    /* 0x0 */ QW posOrigin;
    /* 0x10 */ f32 radOrigin;
    /* 0x14 */ s32 ccand;
    u8 unknown_0x18[0x8];
    /* 0x20 */ SEARCHCAND acand[64];
    /* 0x820 */ QW posCand;
};
#endif
