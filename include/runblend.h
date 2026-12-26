/* SPDX-License-Identifier: GPL-3.0-or-later */
/* RUNBLEND, the run blend a player keeps for each of his gaits (InitMurray, InitBentley and InitAttach start theirs in place): a slow and a
   fast run mixed into one blend aseg, and the sound of its footsteps. func_0020B840 starts it, PostStepLoadRun builds the blend,
   UpdateRunBlendFootsteps plays the steps. BLRUN is in retail's mangled PostStepLoadRun__FP4STEPP5BLRUNPP6ASEGBL, the other names are
   ours. C++ only. */
#ifndef SLY2_RUNBLEND_H
#define SLY2_RUNBLEND_H
#include "types.h"
#include "alo.h"
#include "asega.h"
#include "asegbl.h"

/* one run of the blend: an ASEGBLENTRY (asegbl.h) and its own fields */
struct BLRUN {
    /* 0x00 */ f32 w;               /* the second run's: UpdateRunBlendFootsteps mixes the volumes by it */
    /* 0x04 */ ASEG *paseg;
    u8 unknown_0x8[0x8];
    /* 0x10 */ QW velocity;         /* PostStepLoadRun: the displacement of the root over the aseg divided by its length */
    /* 0x20 */ u8 amrsg[0x10];      /* PostStepLoadRun: FillBlAmrsg fills both */
    /* 0x30 */ u8 amrsgB[0x10];
};
struct RUNBLEND {
    /* 0x00 */ ALO *palo;           /* whom it animates: func_0020B840, PostStepLoadRun */
    /* 0x04 */ ASEGBL *pasegbl;     /* PostStepLoadRun; UpdateRunBlendFootsteps reads its playing handle and its two sections, one a foot */
    u8 unknown_0x8[0x8];
    /* 0x10 */ BLRUN abl[2];
    /* 0x90 */ s32 sfx;             /* the footstep's sound: func_0020B840 (its argument), UpdateRunBlendFootsteps */
    /* 0x94 */ f32 uVolumeSlow;     /* func_0020B840 sets 0.6; UpdateRunBlendFootsteps */
    /* 0x98 */ f32 uVolumeFast;     /* func_0020B840 sets 1.0 */
    /* 0x9C */ s32 afDown[2];       /* UpdateRunBlendFootsteps: whether each foot was past its step */
};

#if defined(__mips__)
SLY2_SIZE_CHECK(BLRUN, 0x40);
SLY2_OFFSET_CHECK(RUNBLEND, sfx, 0x90);
SLY2_OFFSET_CHECK(RUNBLEND, afDown, 0x9C);
#endif
#endif
