// SPDX-License-Identifier: GPL-3.0-or-later
// Smooth the distance from the current position to the goal, optionally
// writing the displacement rate from the smoother to velocity.
#include "types.h"
#include "slotso.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
extern "C" QW g_2a2dd0;
extern "C" QW PosSmooth(QW from, QW to, SMP *smooth, QW *velocity, float dt)
{
    QW delta = VectorSub(to, from);
    float distance = LaneXMoved(SqrtX(SquaredLength(delta)));
    if (distance > 0.0001f) {
        float step;
        float stepDistance = GSmooth__FfffP3SMPPf(0.0f, distance, dt, smooth, &step);
        if (velocity != 0) {
            VectorHolder scale = VectorHolderMoveFloat(step / distance);
            *velocity = VectorScaleX(delta, scale.m_q);
        }
        VectorHolder scale = VectorHolderMoveFloat(stepDistance / distance);
        return ScaleAddX(from, delta, scale.m_q);
    }
    if (velocity != 0)
        *velocity = g_2a2dd0;
    return to;
}
