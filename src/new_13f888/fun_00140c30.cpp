// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "vu0inline.h"
struct JMP;
extern "C" {
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
void AddStepAxisXps(STEP *pstep, int grf, SO *pso, QW posPrev, QW normal, QW pos);
void func_00140C30(JT *pjt, int event, LO *ppath, QW pos, QW tangent, QW posWorld)
{
    if (((ppath->grfo >> 60) & 1) == 0) {
        SetJmpState((JMP *)pjt->PvJmp(), 0, 0, 0);
        return;
    }
    AddStepAxisXps(pjt, event, (SO *)ppath, VectorSub(pos, pjt->posOffset), tangent, posWorld);
}
}
