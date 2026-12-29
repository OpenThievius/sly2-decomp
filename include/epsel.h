/* SPDX-License-Identifier: GPL-3.0-or-later */
/* EPSEL, the episode-select screen object: SetEpselMode, SetEpselHint and LabelFromEpselMode (src/emitter-font/) read it. A BLOT (blot.h) with its own
   fields from 0x110, as JOBBLOT and RESTARTBLOT have; the label ids SetEpselMode clears on every mode change are the BLOT's at 0x70 to 0x78, and it selects
   a label through the blot's select slot as a virtual. C++ only. */
#ifndef SLY2_EPSEL_H
#define SLY2_EPSEL_H
#include "types.h"
#include "blot.h"

struct EPSEL : BLOT {
    /* 0x110 */ s32 episode;       /* SetEpselMode, LabelFromEpselMode (row of g_aalabelEpselMode) */
    /* 0x114 */ s32 episodeNext;   /* SetEpselMode: moved into episode on leaving mode 4 or 6 */
    /* 0x118 */ s32 last;          /* PostEpselLoad (the last unlocked episode), UpdateEpsel (upper bound of episode navigation) */
    /* 0x11C */ s32 mode;          /* SetEpselMode, LabelFromEpselMode */
    /* 0x120 */ s32 sub;           /* SetEpselMode, LabelFromEpselMode (mode 8's column of g_alabelEpselReplay) */
    /* 0x124 */ f32 tMode;         /* SetEpselMode: g_2ddf0c when the mode changed */
    /* 0x128 */ s32 irowReplay;    /* mode 8: the replay row chosen, up to IrowLastEpselReplay (row of g_alabelEpselReplay) */
    /* 0x12C */ s32 hint;          /* SetEpselHint */
    /* 0x130 */ f32 tHint;         /* SetEpselHint: g_2ddf0c when the hint changed */
};

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
s32 LabelFromEpselMode(EPSEL *pepsel);
void SetEpselHint(EPSEL *pepsel, s32 hint);
void SetEpselMode(EPSEL *pepsel, int mode, int sub);
}
#endif

#endif
