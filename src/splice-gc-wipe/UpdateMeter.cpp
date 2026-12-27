// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "blot.h"
#include "sw.h"
#include "jt.h"
#include "sly.h"
#include "murray.h"
#include "bentley.h"
#include "meter.h"
struct SMP;
extern "C" int FBlotLabelPlaying(BLOT *, int);
extern "C" int FFloatsNear__Ffff(float, float, float);
extern "C" int FIsBasicDerivedFrom(void *, int);
extern "C" float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
extern "C" int GetJtPower(JT *);
extern "C" PO *PpoSwFocusBase(SW *);
extern "C" void SeekBlotLabel(float, BLOT *, int);
extern "C" void SetMeterState(METER *, unsigned);
extern "C" SW B_003DD490;
extern SMP D_002C3248;

// Follows the character in focus: the shown health and power move toward the character's, and the state follows the change.
extern "C" void UpdateMeter(METER *meter) {
    if (meter->pblot == 0) {
        return;
    }
    JT *previous = meter->pjt;
    meter->pjt = 0;
    JT *focus = (JT *)PpoSwFocusBase(&B_003DD490);
    if (focus != 0 && FIsBasicDerivedFrom(focus, CID_JT) != 0) {
        meter->pjt = focus;
    }
    if (meter->pjt == 0) {
        meter->power = meter->powerGoal = meter->health = meter->healthGoal = 0.0f;
        if (previous != 0) {
            SetMeterState(meter, METERSTATE_Hidden);
        }
        return;
    }
    if (previous != meter->pjt) {
        if (previous == 0) {
            SetMeterState(meter, METERSTATE_FollowHealth);
        } else {
            SetMeterState(meter, METERSTATE_Switch);
        }
        if (FIsBasicDerivedFrom(meter->pjt, CID_SLY) != 0)
            SetMeterLabels(meter, 0x33D, 0x33E, 0x33F, 0x340, 0x341);
        else if (FIsBasicDerivedFrom(meter->pjt, CID_BENTLEY) != 0)
            SetMeterLabels(meter, 0x347, 0x348, 0x349, 0x34A, 0x34B);
        else if (FIsBasicDerivedFrom(meter->pjt, CID_MURRAY) != 0)
            SetMeterLabels(meter, 0x342, 0x343, 0x344, 0x345, 0x346);
        JT *jt = meter->pjt;
        float health = (float)*jt->pnHealth / (float)jt->field_0xDFC;
        meter->healthGoal = health;
        meter->health = health;
        float power = (float)GetJtPower(jt) / (float)meter->pjt->nPowerMax;
        meter->powerGoal = power;
        meter->power = power;
    }
    switch (meter->state) {
    case METERSTATE_Shown:
    case METERSTATE_Field10C8:
    case METERSTATE_FocusMode4: {
        JT *jt = meter->pjt;
        meter->healthGoal = (float)*jt->pnHealth / (float)jt->field_0xDFC;
        float power = (float)GetJtPower(jt) / (float)meter->pjt->nPowerMax;
        meter->powerGoal = power;
        if (*meter->pjt->pnHealth <= 0) {
            SetMeterState(meter, METERSTATE_Hidden);
            break;
        }
        float shown = meter->health;
        float goal = meter->healthGoal;
        if (goal < shown) {
            SetMeterState(meter, METERSTATE_Damage);
        } else if (shown < goal) {
            SetMeterState(meter, METERSTATE_FollowHealth);
        } else if (FFloatsNear__Ffff(meter->power, power, 0.0001f) == 0) {
            SetMeterState(meter, METERSTATE_FollowPower);
        } else if (meter->pjt->focusMode == 4) {
            SetMeterState(meter, METERSTATE_FocusMode4);
        } else if (meter->pjt->field_0x10C8 != -1) {
            SetMeterState(meter, METERSTATE_Field10C8);
        } else {
            SetMeterState(meter, METERSTATE_Shown);
        }
        break;
    }
    case METERSTATE_Damage:
        if (FBlotLabelPlaying(meter->pblot, meter->alabel[1]) == 0) {
            SetMeterState(meter, METERSTATE_FollowHealth);
        }
        break;
    case METERSTATE_Switch:
        if (FBlotLabelPlaying(meter->pblot, meter->alabel[2]) == 0) {
            SetMeterState(meter, METERSTATE_Shown);
        }
        break;
    case METERSTATE_Hidden: {
        JT *jt = meter->pjt;
        meter->healthGoal = (float)*jt->pnHealth / (float)jt->field_0xDFC;
        meter->powerGoal = (float)GetJtPower(jt) / (float)meter->pjt->nPowerMax;
        if (meter->health < meter->healthGoal) {
            meter->health = meter->healthGoal;
            SeekBlotLabel(1.0f - meter->healthGoal, meter->pblot, METER_SPRITE_HEALTH);
            float power = meter->powerGoal;
            meter->power = power;
            SeekBlotLabel(1.0f - power, meter->pblot, METER_SPRITE_POWER);
            SetMeterState(meter, METERSTATE_Shown);
        }
        break;
    }
    case METERSTATE_FollowHealth: {
        JT *jt = meter->pjt;
        float shown = meter->health;
        float goal = (float)*jt->pnHealth / (float)jt->field_0xDFC;
        meter->healthGoal = goal;
        if (shown < goal) {
            meter->health = goal;
        } else {
            meter->health = GSmooth__FfffP3SMPPf(shown, goal, g_2dded0.dt, &D_002C3248, 0);
        }
        SeekBlotLabel(1.0f - meter->health, meter->pblot, METER_SPRITE_HEALTH);
        if (FFloatsNear__Ffff(meter->health, meter->healthGoal, 0.0001f) != 0) {
            SetMeterState(meter, METERSTATE_Shown);
        }
        break;
    }
    case METERSTATE_FollowPower: {
        float goal = (float)GetJtPower(meter->pjt) / (float)meter->pjt->nPowerMax;
        float shown = meter->power;
        meter->powerGoal = goal;
        if (shown < goal) {
            meter->power = goal;
        } else {
            meter->power = GSmooth__FfffP3SMPPf(shown, goal, g_2dded0.dt, &D_002C3248, 0);
        }
        SeekBlotLabel(1.0f - meter->power, meter->pblot, METER_SPRITE_POWER);
        if (FFloatsNear__Ffff(meter->power, meter->powerGoal, 0.0001f) != 0) {
            SetMeterState(meter, METERSTATE_Shown);
        }
        break;
    }
    }
}
