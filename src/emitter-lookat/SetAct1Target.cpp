// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "lookat.h"
#include "xf.h"

extern "C" {
int FFloatsNear(float a, float b, float tolerance);
struct SO;
void WakeXf(SO *pso, XF *pxf);
}
extern QW g_2a2dd0;

static inline int Near(float first, float second) { return FFloatsNear(first, second, 0.0001f); }

/* x, y and z of two vectors within 0.0001 of each other */
static inline int VectorsNear(QW first, QW second)
{
    return Near(LaneX(first), LaneX(second)) && Near(LaneYInGeneralRegister(first), LaneYInGeneralRegister(second)) &&
           Near(LaneZInGeneralRegister(first), LaneZInGeneralRegister(second));
}

/* sets the target position of a look-at; when it is the first act on its transform and the target moved, the transform's goal follows and wakes */
extern "C" void SetAct1Target(LOOKATGOAL *plookat, QW pos)
{
    QW difference = VectorSub(pos, plookat->posTarget);
    plookat->posTarget = pos;
    if ((void *)plookat->pxf->pactFirst != plookat)
        return;
    if (!VectorsNear(g_2a2dd0, difference)) {
        plookat->pxf->posGoal = pos;
        WakeXf((SO *)plookat->palo, plookat->pxf);
    }
}
