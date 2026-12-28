// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
#include "clock.h"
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

extern "C" void func_001B5D30(MURRAY *pmurray, int focus)
{
    if (focus == pmurray->field_0x17F4)
        return;
    if (pmurray->field_0x17F4 == 0) {
        SetXfKind((ALO *)pmurray, pmurray->pxfLinear, 2);
        SetXfKind((ALO *)pmurray, pmurray->pxfAngular, 2);
    }
    pmurray->field_0x17F4 = focus;
    ASEG *paseg = 0;
    void *psm = 0;
    int grfapl = 1;
    pmurray->tFocusChange = g_2dded0.t;
    switch (focus) {
    case 0:
        SetXfKind((ALO *)pmurray, pmurray->pxfLinear, 1);
        SetXfKind((ALO *)pmurray, pmurray->pxfAngular, 1);
        psm = pmurray->psmFocus;
        pmurray->velGoal = g_2a2dd0;
        break;
    case 2:
        paseg = pmurray->pasegFocusState2;
        grfapl = 9;
        break;
    case 1:
        paseg = ((RUNBLEND *)pmurray->runBlendD)->pasegbl;
        ResetRunBlendFootsteps((RUNBLEND *)pmurray->runBlendD);
        grfapl = 9;
        break;
    }
    RetractAsegaHandle((ASEGA **)&pmurray->field_0x1030);
    RetractSmaRef((SMA **)&pmurray->field_0x1034);
    ApplyAsegToHandle(paseg, (ALO *)pmurray, 0.0f, 1.0f, grfapl, (ASEGA **)&pmurray->field_0x1030);
    func_001F1448((SM *)psm, (ALO *)pmurray, -1, grfapl, (SMA **)&pmurray->field_0x1034);
}
