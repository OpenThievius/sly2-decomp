// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "act.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" void ActivateAct(ACT *pact);
extern "C" QW g_2a2da0;

/* Makes *presult the unit vector of *pvector, or *pfallback when it is too short; returns its length in lane x. */
static inline QW NormalizeOrFallback(QW *presult, const QW *pvector, const QW *pfallback)
{
    QW vector = VectorFromQuad(*pvector);
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < 0.0001f)
        *presult = *pfallback;
    else
        *presult = ScaleByReciprocalX(vector, length);
    return length;
}

/* The slot-1 entry of a kind-9 act: starts it with its vector as the velocity, the unit vector as the goal and the length as the goal's velocity. */
extern "C" void func_0012E120(ACT9 *pact)
{
    ActivateAct(&pact->act);
    pact->act.pxf->vel = *(QW *)&pact->vec20;
    pact->act.pxf->posGoal = *(QW *)&pact->vec20;
    QW length = NormalizeOrFallback(&pact->act.pxf->posGoal, &pact->act.pxf->posGoal, &g_2a2da0);
    StoreLaneXWord(&pact->act.pxf->velGoal, length);
    ((VECTOR *)&pact->act.pxf->field_0xE0)->x = 0.0f;
}
