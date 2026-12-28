/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SOHITTURNER: class 74 of retail's class table, 0x1E0 bytes, a SOHIT (include/sohit.h) that turns towards a target while it flies and
   counts as touched when its time is up. The name is ours: the class has none. Its vtable (0x2D1328) holds SoHitTurner_Init (slot 7, the
   init), SoHitTurner_Update (16, the update), SoHitTurner_AdjustNewXp (55, a new contact) and UntriggerDialog (61, which objects it passes through).
   Fields are read by those and by SoHitTurner_SetIgnore, which lies between them and the next class. C++ only. */
#ifndef SLY2_SOHITTURNER_H
#define SLY2_SOHITTURNER_H
#include "sohit.h"

struct SOHITTURNER : SOHIT {
    /* 0x1C0 */ f32 tTouch;     /* SoHitTurner_SetIgnore sets it dtTouch from now; SoHitTurner_Update calls slot 82 when it has passed */
    /* 0x1C4 */ f32 dtTouch;    /* SoHitTurner_SetIgnore: 0 for no limit */
    /* 0x1C8 */ SO *psoIgnore;  /* UntriggerDialog: it passes through this object; SoHitTurner_SetIgnore sets it and recomputes the filter */
    /* 0x1CC */ s32 fBounce;    /* SoHitTurner_AdjustNewXp: set, only a SOHIT touches it, and any contact bounces it fully */
    /* 0x1D0 */ LO *ploTarget;  /* SoHitTurner_Update turns its velocity towards it */
    /* 0x1D4 */ f32 dradTurn;   /* the same: the angular speed, 0 for none */
    u8 unknown_0x1D8[0x8];
};

#if defined(__mips__)
SLY2_SIZE_CHECK(SOHITTURNER, 0x1E0);
SLY2_OFFSET_CHECK(SOHITTURNER, tTouch, 0x1C0);
SLY2_OFFSET_CHECK(SOHITTURNER, dradTurn, 0x1D4);
#endif
#endif
