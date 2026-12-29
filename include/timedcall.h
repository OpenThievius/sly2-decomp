/* SPDX-License-Identifier: GPL-3.0-or-later */
/* TIMEDCALL, a script call the world runs at a time (SW::ptimedcallFirst in sw.h, sorted by `tFire`), and CPair, the
   Splice pair it keeps. Field names and meanings are ours, from the three functions that touch them: AddSwTimedCall
   fills a fresh entry from a slot heap and links it in time order, CancelSwTimedCall finds one by `idCall` and frees
   it with its pair, ScheduleScriptCall hands AddSwTimedCall the pair it built. `idCall` is -1 for a call with an
   owner and a running count (SW 0x3D6C) otherwise. CPair is 8 bytes of reference count and padding, a CRef and the next
   pair of the list; 27 sources still write their own copy. splicenodes.h sizes CPair's slot heap with it. C and C++. */
#ifndef SLY2_TIMEDCALL_H
#define SLY2_TIMEDCALL_H
#include "cref.h"
#include "gcnode.h"

struct CPair {
    /* 0x00 */ s32 cref;            /* the reference count AddSwTimedCall bumps and CancelSwTimedCall drops */
    /* 0x04 */ GCLINKS links;       /* the neighbours in the pair pool's lists (UnlinkPairNode) */
    /* 0x08 */ CRef ref;
    /* 0x10 */ struct CPair *next;
};

struct TIMEDCALL {
    /* 0x00 */ f32 tFire;           /* AddSwTimedCall keeps the list sorted by it */
    /* 0x04 */ void *powner;        /* 0 for a call made by a script; AddSwTimedCall stores it before choosing `idCall` */
    /* 0x08 */ struct CPair *ppair;
    /* 0x0C */ s32 idCall;
    /* 0x10 */ struct TIMEDCALL *pnext;
};

#if defined(__mips__)
typedef char check_CPair_ref[((unsigned int)&((struct CPair *)0)->ref == 0x08) ? 1 : -1];
typedef char check_CPair_next[((unsigned int)&((struct CPair *)0)->next == 0x10) ? 1 : -1];
typedef char check_TIMEDCALL_ppair[((unsigned int)&((struct TIMEDCALL *)0)->ppair == 0x08) ? 1 : -1];
typedef char check_TIMEDCALL_idCall[((unsigned int)&((struct TIMEDCALL *)0)->idCall == 0x0C) ? 1 : -1];
typedef char check_TIMEDCALL_pnext[((unsigned int)&((struct TIMEDCALL *)0)->pnext == 0x10) ? 1 : -1];
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
struct SAVEPATH;

extern "C" {
void ConvertListToSavePath(CPair *plist, SAVEPATH *ppath);
}
#endif

#endif
