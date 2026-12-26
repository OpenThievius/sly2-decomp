// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "jt.h"
#include "meter.h"
extern "C" int FBlotLabelPlaying(void *, int);
extern "C" int FFloatsNear__Ffff(float, float, float);
extern "C" int FIsBasicDerivedFrom(void *, int);
extern "C" float GSmooth__FfffP3SMPPf(float, float, float, void *, float *);
extern "C" int GetJtPower(void *);
extern "C" void *PpoSwFocusBase(void *);
extern "C" void SeekBlotLabel(void *, int, float);
extern "C" void SetMeterState(METER *, int);
extern char B_003DD490[];
extern char D_002C3248[];
static inline void SetMeterIds(METER *self, int first, int second, int third, int fourth, int fifth)
{
    self->alabel[0] = first;
    self->alabel[1] = second;
    self->alabel[2] = third;
    self->alabel[3] = fourth;
    self->alabel[4] = fifth;
}
extern "C" void UpdateMeter(METER *self) {
    if (self->pblot == 0) {
        return;
    }
    JT *previous = self->pjt;
    self->pjt = 0;
    JT *focus = (JT *)PpoSwFocusBase(B_003DD490);
    if (focus != 0 && FIsBasicDerivedFrom(focus, 0x34) != 0) {
        self->pjt = focus;
    }
    if (self->pjt == 0) {
        float zero = 0.0f;
        self->healthGoal = zero;
        self->health = zero;
        self->powerGoal = zero;
        self->power = zero;
        if (previous != 0) {
            SetMeterState(self, 0);
        }
        return;
    }
    if (previous != self->pjt) {
        if (previous == 0) {
            SetMeterState(self, 3);
        } else {
            SetMeterState(self, 5);
        }
        if (FIsBasicDerivedFrom(self->pjt, 0x35) != 0)
            SetMeterIds(self, 0x33D, 0x33E, 0x33F, 0x340, 0x341);
        else if (FIsBasicDerivedFrom(self->pjt, 0x37) != 0)
            SetMeterIds(self, 0x347, 0x348, 0x349, 0x34A, 0x34B);
        else if (FIsBasicDerivedFrom(self->pjt, 0x36) != 0)
            SetMeterIds(self, 0x342, 0x343, 0x344, 0x345, 0x346);
        JT *player = self->pjt;
        float health = (float)*player->pnHealth / (float)player->field_0xDFC;
        self->healthGoal = health;
        self->health = health;
        float power = (float)GetJtPower(player) / (float)self->pjt->nPowerMax;
        self->powerGoal = power;
        self->power = power;
    }
    switch (self->state) {
    case 1:
    case 6:
    case 7: {
        JT *player = self->pjt;
        self->healthGoal = (float)*player->pnHealth / (float)player->field_0xDFC;
        float power = (float)GetJtPower(player) / (float)self->pjt->nPowerMax;
        self->powerGoal = power;
        if (*self->pjt->pnHealth <= 0) {
            SetMeterState(self, 0);
            break;
        }
        float shown = self->health;
        float goal = self->healthGoal;
        if (goal < shown) {
            SetMeterState(self, 2);
        } else if (shown < goal) {
            SetMeterState(self, 3);
        } else if (FFloatsNear__Ffff(self->power, power, 0.0001f) == 0) {
            SetMeterState(self, 4);
        } else if (self->pjt->focusMode == 4) {
            SetMeterState(self, 7);
        } else if (self->pjt->field_0x10C8 != -1) {
            SetMeterState(self, 6);
        } else {
            SetMeterState(self, 1);
        }
        break;
    }
    case 2:
        if (FBlotLabelPlaying(self->pblot, self->alabel[1]) == 0) {
            SetMeterState(self, 3);
        }
        break;
    case 5:
        if (FBlotLabelPlaying(self->pblot, self->alabel[2]) == 0) {
            SetMeterState(self, 1);
        }
        break;
    case 0: {
        JT *player = self->pjt;
        self->healthGoal = (float)*player->pnHealth / (float)player->field_0xDFC;
        self->powerGoal = (float)GetJtPower(player) / (float)self->pjt->nPowerMax;
        if (self->health < self->healthGoal) {
            self->health = self->healthGoal;
            SeekBlotLabel(self->pblot, 0x34F, 1.0f - self->healthGoal);
            float power = self->powerGoal;
            self->power = power;
            SeekBlotLabel(self->pblot, 0x350, 1.0f - power);
            SetMeterState(self, 1);
        }
        break;
    }
    case 3: {
        JT *player = self->pjt;
        float shown = self->health;
        float goal = (float)*player->pnHealth / (float)player->field_0xDFC;
        self->healthGoal = goal;
        if (shown < goal) {
            self->health = goal;
        } else {
            self->health = GSmooth__FfffP3SMPPf(shown, goal, g_2dded0.dt, D_002C3248, 0);
        }
        SeekBlotLabel(self->pblot, 0x34F, 1.0f - self->health);
        if (FFloatsNear__Ffff(self->health, self->healthGoal, 0.0001f) != 0) {
            SetMeterState(self, 1);
        }
        break;
    }
    case 4: {
        float goal = (float)GetJtPower(self->pjt) / (float)self->pjt->nPowerMax;
        float shown = self->power;
        self->powerGoal = goal;
        if (shown < goal) {
            self->power = goal;
        } else {
            self->power = GSmooth__FfffP3SMPPf(shown, goal, g_2dded0.dt, D_002C3248, 0);
        }
        SeekBlotLabel(self->pblot, 0x350, 1.0f - self->power);
        if (FFloatsNear__Ffff(self->power, self->powerGoal, 0.0001f) != 0) {
            SetMeterState(self, 1);
        }
        break;
    }
    }
}
