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

extern "C" void func_001B5D30(MURRAY *m, int focus)
{
    if (focus == m->field_0x17F4)
        return;
    if (m->field_0x17F4 == 0) {
        SetXfKind(m, m->pxfLinear, 2);
        SetXfKind(m, m->pxfAngular, 2);
    }
    m->field_0x17F4 = focus;
    void *paseg = 0;
    void *psm = 0;
    int grfapl = 1;
    m->tFocusChange = g_2dded0.t;
    switch (focus) {
    case 0:
        SetXfKind(m, m->pxfLinear, 1);
        SetXfKind(m, m->pxfAngular, 1);
        psm = m->psmFocus;
        m->velGoal = g_2a2dd0;
        break;
    case 2:
        paseg = m->pasegFocusState2;
        grfapl = 9;
        break;
    case 1:
        paseg = ((RUNBLEND *)m->runBlendD)->pasegbl;
        ResetRunBlendFootsteps(m->runBlendD);
        grfapl = 9;
        break;
    }
    RetractAsegaHandle(&m->field_0x1030);
    RetractSmaRef(&m->field_0x1034);
    ApplyAsegToHandle(0.0f, 1.0f, paseg, m, grfapl, &m->field_0x1030);
    func_001F1448(psm, m, -1, grfapl, &m->field_0x1034);
}
