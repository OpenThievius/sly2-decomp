// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
struct ATTACH;
extern "C" void *PasegAttachBase(ATTACH *attach, int *secondary);
struct JTZAP;
extern "C" void *bevy_player_p7_damage_1a23f8(JTZAP *pzap, int *out);
struct JMP;
extern "C" void *PasegJmpBase(JMP *pjmp, int *pgrf);
extern "C" void SetStepHullPart(STEP *pstep, GEOM *pgeomSource, int fRecompute);

extern "C" void SetMurrayAnimBase(MURRAY *self)
{
    int secondary = 0;
    GEOM *paseg;
    switch (self->state) {
    case MURRAYS_Attach:
        paseg = (GEOM *)PasegAttachBase((ATTACH *)self->PvAttach(), &secondary);
        break;
    case MURRAYS_Zap:
        paseg = (GEOM *)bevy_player_p7_damage_1a23f8((JTZAP *)self->PvZap(), &secondary);
        break;
    case MURRAYS_Jump:
        if (self->ploCarried != 0)
            paseg = (GEOM *)self->pasegCarry;
        else
            paseg = (GEOM *)PasegJmpBase((JMP *)self->PvJmp(), &secondary);
        break;
    case MURRAYS_Carry:
        paseg = (GEOM *)self->apasegByIndex[self->iapasegByIndex];
        break;
    default:
        paseg = (GEOM *)self->apasegState[self->state];
        break;
    }
    if (paseg == 0)
        paseg = (GEOM *)self->pasegDefault;
    SetStepHullPart(self, paseg, secondary);
}
