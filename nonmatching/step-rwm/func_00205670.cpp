// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" void func_002057E8(STEP *, QW (*)[3]);
extern "C" s32 FIntersectRayTriangle(QW, QW, QW, QW, QW, float *, float *);
extern "C" QW g_2a2dc0;

extern "C" s32 func_00205670(STEP *step, QW start, QW end, QW *hit)
{
    if (!step->psoSurface)
        return 0;
    QW triangles[2][3];
    func_002057E8(step, triangles);
    QW delta = VectorSub(end, start);
    QW length = SqrtX(SquaredLength(delta));
    VECTOR direction;
    if (LaneX(length) < 0.0001f) {
        *(QW *)&direction = g_2a2dc0;
    } else {
        *(QW *)&direction = ScaleByReciprocalX(delta, length);
    }
    float distance = LaneXMoved(length);
    for (QW (*triangle)[3] = triangles; triangle < triangles + 2; triangle++) {
        float t;
        if ((FIntersectRayTriangle(*(QW *)&direction, start, (*triangle)[0], (*triangle)[1], (*triangle)[2], &t, 0) & 1) && t <= distance) {
            *hit = VectorAdd(start, VectorScaleX(*(QW *)&direction, VectorHolderFromFloat(t).m_q));
            return 1;
        }
    }
    return 0;
}
