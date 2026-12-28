// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
int FFloatsNear(float a, float b, float tolerance);
struct SO;
void WakeXf(SO *pso, XF *pxf);
extern QW g_2a2dd0;
}

#define OFFSET_TOLERANCE 0.0001f

static inline int Near(float a, float b) { return FFloatsNear(a, b, OFFSET_TOLERANCE); }
static inline int Near3(QW p, QW q)
{
    return Near(LaneX(p), LaneXMoved(q)) && Near(LaneYInGeneralRegister(p), LaneYInGeneralRegister(q)) &&
           Near(LaneZInGeneralRegister(p), LaneZInGeneralRegister(q));
}

/* moves the act's offset, and the goals of its transform by the change when the act is the transform's top one */
extern "C" void SetActadjOffset(ACTADJ *pactadj, QW offset)
{
    QW dpos = VectorSub(offset, pactadj->offset);
    pactadj->offset = offset;
    if (pactadj->act.pxf->pactFirst != &pactadj->act)
        return;
    if (!Near3(g_2a2dd0, dpos)) {
        pactadj->act.pxf->posGoal = VectorAdd(pactadj->act.pxf->posGoal, dpos);
        pactadj->act.pxf->field_0xE0 = VectorAdd(pactadj->act.pxf->field_0xE0, dpos);
        WakeXf((SO *)pactadj->act.palo, pactadj->act.pxf);
    }
}
