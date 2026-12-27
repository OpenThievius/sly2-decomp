// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
extern "C" void *PasegAttachBase(void *, int *);
extern "C" void *bevy_player_p7_damage_1a23f8(void *, int *);
extern "C" void *func_0019C870(void *, int *);
extern "C" void func_00203D00(MURRAY *, void *, int);

void SetMurrayAnimBase(MURRAY *self)
{
    int secondary = 0;
    void *paseg;
    switch (self->state) {
    case MURRAYS_Attach:
        paseg = PasegAttachBase(self->PvAttach(), &secondary);
        break;
    case MURRAYS_Zap:
        paseg = bevy_player_p7_damage_1a23f8(self->PvZap(), &secondary);
        break;
    case MURRAYS_Jump:
        if (self->ploCarried != 0)
            paseg = self->pasegCarry;
        else
            paseg = func_0019C870(self->PvJmp(), &secondary);
        break;
    case MURRAYS_Carry:
        paseg = self->apasegByIndex[self->iapasegByIndex];
        break;
    default:
        paseg = self->apasegState[self->state];
        break;
    }
    if (paseg == 0)
        paseg = self->pasegDefault;
    func_00203D00(self, paseg, secondary);
}
