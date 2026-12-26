/* SPDX-License-Identifier: GPL-3.0-or-later */
/* METER, the health and power meter of the player character: InitMeter, UpdateMeter and SetMeterState agree on the layout. C++ only. */
#ifndef SLY2_METER_H
#define SLY2_METER_H
#include "types.h"

struct JT;
struct BLOT;

struct METER {
    u8 unknown_0x0[0x20];
    /* 0x20 */ f32 health;      /* what is shown, as a fraction */
    /* 0x24 */ f32 healthGoal;  /* the character's, which the shown one follows */
    /* 0x28 */ f32 power;
    /* 0x2C */ f32 powerGoal;
    /* 0x30 */ u32 state;       /* SetMeterState */
    /* 0x34 */ JT *pjt;         /* the character, 0 for none */
    /* 0x38 */ BLOT *pblot;
    /* 0x3C */ s32 alabel[5];   /* the blot's labels for this character */
};
#endif
