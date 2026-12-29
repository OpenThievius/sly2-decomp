// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "carry.h"
#include "clock.h"
struct XF;
extern "C" void ReleaseAct(void *);
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" void SetSoNoXpsAll(SO *, int);
struct LO;
extern "C" void AttachLo(LO *plo, LO *ploParent, int grf);
struct SW;
extern "C" void RecalcSwOxfFilterForObject(SW *world, SO *object);
extern "C" SW g_sw;
extern "C" void DetachMurrayObject(MURRAY *pmurray)
{
    ReleaseAct(&pmurray->field_0x13F4);
    ReleaseAct(&pmurray->field_0x13F8);
    ReleaseAct(&pmurray->field_0x13FC);
    ReleaseAct(&pmurray->field_0x1400);
    ReleaseAct(&pmurray->field_0x1600);
    ReleaseAct(&pmurray->field_0x1604);
    ReleaseAct(&pmurray->field_0x1608);
    ReleaseAct(&pmurray->field_0x160C);
    ReleaseAct(&pmurray->field_0x1618);
    ReleaseAct(&pmurray->field_0x161C);
    ReleaseAct(&pmurray->field_0x1620);
    ReleaseAct(&pmurray->field_0x1624);
    LO *plo = pmurray->ploCarried;
    if (plo == 0)
        return;
    plo->HandleSpliceEvent(6, 0, 0, 0, 0);
    SO *pso = ((CARRY *)pmurray->ploCarried)->pso;
    SetXfKind(pso, pso->pxfLinear, pmurray->field_0x1404);
    SetXfKind(pso, pso->pxfAngular, pmurray->field_0x1408);
    SetSoNoXpsAll(pso, 0);
    AttachLo(pso, 0, 0xF);
    pmurray->psoDropped = pso;
    pmurray->field_0x1434 = g_2dded0.t;
    RecalcSwOxfFilterForObject(&g_sw, pmurray);
}
