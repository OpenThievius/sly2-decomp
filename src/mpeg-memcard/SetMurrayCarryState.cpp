// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
#include "clock.h"
#include "asega.h"
#include "runblend.h"
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
void ResetRunBlendFootsteps(RUNBLEND *prunbl);
void RetractAsegaHandle(ASEGA **ppasega);
void RetractSmaRef(SMA **ppsma);
void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
void func_001F1448(SM *psm, ALO *paloRoot, int oidInitial, int grfapl, SMA **ppsma);
extern QW g_2a2dd0;
}

void SetMurrayCarryState(MURRAY *pmurray, int carrys)
{
    int carrysOld = pmurray->iapasegByIndex;
    if (carrys == carrysOld)
        return;
    if (carrysOld == 0) {
        SetXfKind((ALO *)pmurray, pmurray->pxfLinear, 2);
        SetXfKind((ALO *)pmurray, pmurray->pxfAngular, 2);
    } else if (carrysOld >= 0) {
        if (carrysOld < 3) {
            ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
            ASEG *paseg = pasega->paseg;
            pmurray->uPhase = pasega->tLocal / paseg->tLength;
        }
    }
    pmurray->iapasegByIndex = carrys;
    ASEG *paseg = 0;
    SM *psm = 0;
    int grfapl = 1;
    float tStart = 0.0f;
    pmurray->tCarryStateChange = g_2dded0.t;
    switch (carrys) {
    case 0:
        SetXfKind((ALO *)pmurray, pmurray->pxfLinear, 1);
        SetXfKind((ALO *)pmurray, pmurray->pxfAngular, 1);
        psm = pmurray->psmCarry;
        pmurray->velGoal = g_2a2dd0;
        break;
    case 1:
        paseg = (ASEG *)((RUNBLEND *)pmurray->runBlendCarry)->pasegbl;
        tStart = pmurray->uPhase * paseg->tLength;
        ResetRunBlendFootsteps((RUNBLEND *)pmurray->runBlendA);
        grfapl = 9;
        break;
    case 2:
        paseg = pmurray->pasegCarryState2;
        grfapl = 9;
        tStart = pmurray->uPhase * paseg->tLength;
        break;
    }
    RetractAsegaHandle((ASEGA **)&pmurray->field_0x1030);
    RetractSmaRef((SMA **)&pmurray->field_0x1034);
    ApplyAsegToHandle((ASEG *)paseg, (ALO *)pmurray, tStart, 1.0f, grfapl, (ASEGA **)&pmurray->field_0x1030);
    func_001F1448(psm, (ALO *)pmurray, -1, grfapl, (SMA **)&pmurray->field_0x1034);
}
