// SPDX-License-Identifier: GPL-3.0-or-later
#include "attach.h"
#include "clock.h"
extern "C" void SetAttachSubstate(ATTACH *, int);
extern "C" void SetJtJtcs(SLY *, int);
extern "C" void EnsureAloSfx__FP3ALO(SLY *);
extern "C" void Carry_SetState(u8 *pcarry, int);

/* Ends the current attach and starts one of `kind` on the target, in that kind's first substate. */
extern "C" void StartAttach(ATTACH *pattach, unsigned kind, LO *ptarget, s32 imember)
{
    int substate;
    SetAttachSubstate(pattach, -1);
    pattach->kind = kind;
    pattach->t = g_2dded0.t;
    pattach->imember = imember;
    pattach->ptarget = ptarget;
    SLY *pjt = pattach->pjt;
    pjt->SetMode(2);
    switch (kind) {
    case 0:
    case 13:
        substate = 5;
        break;
    case 6: {
        SLY *psly = pattach->pjt;
        substate = 0;
        psly->field_0x1854 = ptarget;
        SetJtJtcs(psly, 0);
        EnsureAloSfx__FP3ALO(psly);
        break;
    }
    case 5:
    case 9:
        pattach->carryTarget = pattach->ptarget;
        Carry_SetState(pattach->carry, 0);
        substate = 0;
        break;
    case 8:
        substate = 7;
        ForgetJtGuards(pattach);
        break;
    case 1:
        substate = 0;
        ForgetJtGuards(pattach);
        break;
    case 11:
    case 12:
        substate = 0;
        pattach->noHold = 1;
        break;
    default:
        substate = 0;
        break;
    }
    SetAttachSubstate(pattach, substate);
}
