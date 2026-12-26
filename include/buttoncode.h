/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CODE, a button code (0x1C bytes), and CODELIST, the singly linked list of them: AdvanceButtonCodes counts the buttons entered, UpdateCodes
   runs the longest code entered whole. C++ only. */
#ifndef SLY2_BUTTONCODE_H
#define SLY2_BUTTONCODE_H
#include "types.h"
#include "sl.h"

struct CODE {
    /* 0x00 */ s32 *agrfSequence;       /* the button words to enter, in order: AdvanceButtonCodes */
    /* 0x04 */ s32 cgrfSequence;        /* how many: AdvanceButtonCodes, UpdateCodes */
    /* 0x08 */ void (*pfnAction)(int);  /* UpdateCodes calls it with nArg */
    /* 0x0C */ s32 nArg;
    /* 0x10 */ s32 igrfMatched;         /* how many have been entered: AdvanceButtonCodes, UpdateCodes */
    /* 0x14 */ s32 fRemove;             /* UpdateCodes takes the code out of the list when it is set */
    /* 0x18 */ struct CODE *next;       /* AdvanceButtonCodes */
};

struct CODELIST : SL {
    /* 0xC */ f32 tJudge; /* AdvanceButtonCodes sets the real time from which UpdateCodes judges the codes; 0 when there is nothing to judge */
};
#endif
