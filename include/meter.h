/* SPDX-License-Identifier: GPL-3.0-or-later */
/* METER, the health and power meter of the player character: InitMeter, UpdateMeter and SetMeterState agree on the layout. C++ only. */
#ifndef SLY2_METER_H
#define SLY2_METER_H
#include "types.h"

struct JT;
struct BLOT;

/* METER::state */
enum METERSTATE {
    METERSTATE_Hidden = 0,       /* no character or no health left */
    METERSTATE_Shown = 1,
    METERSTATE_Damage = 2,       /* the health fell below the shown one */
    METERSTATE_FollowHealth = 3,
    METERSTATE_FollowPower = 4,
    METERSTATE_Switch = 5,       /* the character changed */
    METERSTATE_Field10C8 = 6,    /* JT::field_0x10C8 is not -1 */
    METERSTATE_FocusMode4 = 7,   /* JT::focusMode is 4 */
    METERSTATE_Count = 8
};

/* the labels of the blot's two bar sprites */
#define METER_SPRITE_HEALTH 0x34F
#define METER_SPRITE_POWER 0x350

struct METER {
    u8 unknown_0x0[0x20];
    /* 0x20 */ f32 health;      /* what is shown, as a fraction */
    /* 0x24 */ f32 healthGoal;  /* the character's, which the shown one follows */
    /* 0x28 */ f32 power;
    /* 0x2C */ f32 powerGoal;
    /* 0x30 */ u32 state;       /* METERSTATE: SetMeterState */
    /* 0x34 */ JT *pjt;         /* the character, 0 for none */
    /* 0x38 */ BLOT *pblot;
    /* 0x3C */ s32 alabel[5];   /* the blot's labels for this character */
};

static inline void SetMeterLabels(METER *meter, int label0, int label1, int label2, int label3, int label4)
{
    meter->alabel[0] = label0;
    meter->alabel[1] = label1;
    meter->alabel[2] = label2;
    meter->alabel[3] = label3;
    meter->alabel[4] = label4;
}

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void SetMeterState(METER *meter, unsigned state);
}
#endif

#endif
