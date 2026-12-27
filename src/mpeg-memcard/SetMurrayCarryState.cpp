// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
#include "clock.h"
#include "asega.h"
#include "runblend.h"
extern "C" {
void SetXfKind(void *, XF *, int);
void ResetRunBlendFootsteps(void *);
void RetractAsegaHandle(void *);
void RetractSmaRef(void *);
void ApplyAsegToHandle(float, float, void *, void *, int, void *);
void func_001F1448(void *, void *, int, int, void *);
extern QW g_2a2dd0;
}

void SetMurrayCarryState(MURRAY *pmurray, int carrys)
{
    int carrysOld = pmurray->iapasegByIndex;
    if (carrys == carrysOld)
        return;
    if (carrysOld == 0) {
        SetXfKind(pmurray, pmurray->pxfLinear, 2);
        SetXfKind(pmurray, pmurray->pxfAngular, 2);
    } else if (carrysOld >= 0) {
        if (carrysOld < 3) {
            ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
            ASEG *paseg = pasega->paseg;
            pmurray->uPhase = pasega->tLocal / paseg->tLength;
        }
    }
    pmurray->iapasegByIndex = carrys;
    ASEG *paseg = 0;
    void *psm = 0;
    int grfapl = 1;
    float tStart = 0.0f;
    pmurray->tCarryStateChange = g_2dded0.t;
    switch (carrys) {
    case 0:
        SetXfKind(pmurray, pmurray->pxfLinear, 1);
        SetXfKind(pmurray, pmurray->pxfAngular, 1);
        psm = pmurray->psmCarry;
        pmurray->velGoal = g_2a2dd0;
        break;
    case 1:
        paseg = (ASEG *)((RUNBLEND *)pmurray->runBlendCarry)->pasegbl;
        tStart = pmurray->uPhase * paseg->tLength;
        ResetRunBlendFootsteps(pmurray->runBlendA);
        grfapl = 9;
        break;
    case 2:
        paseg = pmurray->pasegCarryState2;
        grfapl = 9;
        tStart = pmurray->uPhase * paseg->tLength;
        break;
    }
    RetractAsegaHandle(&pmurray->field_0x1030);
    RetractSmaRef(&pmurray->field_0x1034);
    ApplyAsegToHandle(tStart, 1.0f, paseg, pmurray, grfapl, &pmurray->field_0x1030);
    func_001F1448(psm, pmurray, -1, grfapl, &pmurray->field_0x1034);
}
