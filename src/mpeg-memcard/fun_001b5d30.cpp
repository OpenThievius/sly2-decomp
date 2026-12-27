// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
#include "clock.h"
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

extern "C" void func_001B5D30(MURRAY *pmurray, int focus)
{
    if (focus == pmurray->field_0x17F4)
        return;
    if (pmurray->field_0x17F4 == 0) {
        SetXfKind(pmurray, pmurray->pxfLinear, 2);
        SetXfKind(pmurray, pmurray->pxfAngular, 2);
    }
    pmurray->field_0x17F4 = focus;
    void *paseg = 0;
    void *psm = 0;
    int grfapl = 1;
    pmurray->tFocusChange = g_2dded0.t;
    switch (focus) {
    case 0:
        SetXfKind(pmurray, pmurray->pxfLinear, 1);
        SetXfKind(pmurray, pmurray->pxfAngular, 1);
        psm = pmurray->psmFocus;
        pmurray->velGoal = g_2a2dd0;
        break;
    case 2:
        paseg = pmurray->pasegFocusState2;
        grfapl = 9;
        break;
    case 1:
        paseg = ((RUNBLEND *)pmurray->runBlendD)->pasegbl;
        ResetRunBlendFootsteps(pmurray->runBlendD);
        grfapl = 9;
        break;
    }
    RetractAsegaHandle(&pmurray->field_0x1030);
    RetractSmaRef(&pmurray->field_0x1034);
    ApplyAsegToHandle(0.0f, 1.0f, paseg, pmurray, grfapl, &pmurray->field_0x1030);
    func_001F1448(psm, pmurray, -1, grfapl, &pmurray->field_0x1034);
}
