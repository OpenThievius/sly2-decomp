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

void SetMurrayCarryState(MURRAY *m, int carrys)
{
    int old = m->iapasegByIndex;
    if (carrys == old)
        return;
    if (old == 0) {
        SetXfKind(m, m->pxfLinear, 2);
        SetXfKind(m, m->pxfAngular, 2);
    } else if (old >= 0) {
        if (old < 3) {
            ASEGA *pasega = (ASEGA *)m->field_0x1030;
            ASEG *paseg = pasega->paseg;
            m->uPhase = pasega->tLocal / paseg->tLength;
        }
    }
    m->iapasegByIndex = carrys;
    ASEG *paseg = 0;
    void *psm = 0;
    int grfapl = 1;
    float tStart = 0.0f;
    m->tCarryStateChange = g_2dded0.t;
    switch (carrys) {
    case 0:
        SetXfKind(m, m->pxfLinear, 1);
        SetXfKind(m, m->pxfAngular, 1);
        psm = m->psmCarry;
        m->velGoal = g_2a2dd0;
        break;
    case 1:
        paseg = (ASEG *)((RUNBLEND *)m->runBlendCarry)->pasegbl;
        tStart = m->uPhase * paseg->tLength;
        ResetRunBlendFootsteps(m->runBlendA);
        grfapl = 9;
        break;
    case 2:
        paseg = m->pasegCarryState2;
        grfapl = 9;
        tStart = m->uPhase * paseg->tLength;
        break;
    }
    RetractAsegaHandle(&m->field_0x1030);
    RetractSmaRef(&m->field_0x1034);
    ApplyAsegToHandle(tStart, 1.0f, paseg, m, grfapl, &m->field_0x1030);
    func_001F1448(psm, m, -1, grfapl, &m->field_0x1034);
}
