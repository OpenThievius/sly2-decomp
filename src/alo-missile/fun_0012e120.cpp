// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "act.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" void ActivateAct(struct ACT *pact);
extern "C" QW g_2a2da0;

#define SHORTEST_NORMALIZED_LENGTH 0.0001f

/* Makes *presult the unit vector of *pvector, or *pfallback when it is too short; returns its length in lane x. */
static inline QW NormalizeOrFallback(QW *presult, const QW *pvector, const QW *pfallback)
{
    QW vector = VectorFromQuad(*pvector);
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < SHORTEST_NORMALIZED_LENGTH)
        *presult = *pfallback;
    else
        *presult = ScaleByReciprocalX(vector, length);
    return length;
}

/* Starts a kind-9 act: its vector becomes the transform's velocity, the unit vector the goal and the length the goal's velocity. */
extern "C" void func_0012E120(ACT9 *pact)
{
    ActivateAct(&pact->act);
    pact->act.pxf->vel = *(QW *)&pact->vec20;
    pact->act.pxf->posGoal = *(QW *)&pact->vec20;
    QW length = NormalizeOrFallback(&pact->act.pxf->posGoal, &pact->act.pxf->posGoal, &g_2a2da0);
    StoreLaneXWord(&pact->act.pxf->velGoal, length);
    ((VECTOR *)&pact->act.pxf->field_0xE0)->x = 0.0f;
}
