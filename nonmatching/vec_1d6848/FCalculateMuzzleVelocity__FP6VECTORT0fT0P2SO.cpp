// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
float sinf(float);
float cosf(float);
float tanf(float);
float atan2f(float, float);
extern QW g_2a2dc0;
extern QW g_2a2dd0;

QW FCalculateMuzzleVelocity__FP6VECTORT0fT0P2SO(QW from, QW to, float blend, QW gravity, void *so)
{
    VECTOR delta;
    VECTOR launch;
    float sine = sinf(blend);
    *(QW *)&delta = VectorSub(to, from);
    float rise = delta.z;
    delta.z = 0.0f;
    float run = LaneX(SqrtX(SquaredLength(*(QW *)&delta)));
    float angle = atan2f(rise, run);
    if (angle < 0.0f)
        angle = 0.0f;
    float pitch = angle + (1.5707964f - angle) * sine;
    float speed = LaneX(DotProduct(gravity, g_2a2dc0));
    float denominator = 2.0f * (rise - run * tanf(pitch));
    speed = speed / denominator;
    if (speed <= 0.0f)
        return g_2a2dd0;
    speed = run * Sqrt(speed) / cosf(pitch);
    launch = delta;
    launch.z = run * tanf(pitch);
    QW direction = *(QW *)&launch;
    *(QW *)&launch = VectorScaleX(ScaleByReciprocalX(direction, SqrtX(SquaredLength(direction))), VectorHolderFromFloat(speed).m_q);
    return *(QW *)&launch;
}
}
