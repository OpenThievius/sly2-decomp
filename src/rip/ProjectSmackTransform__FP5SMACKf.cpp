// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ripkinds.h"


extern "C" {
extern float g_2dded0[2]; /* the clock: the time, then the step */
extern char B_002DDF40[]; /* the camera */
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, void *);
QW ConvertCmScreenToWorld(void *, QW);
}

/* Steers the effect in camera space to the end of its flight in the life it has left, and puts it there in the world. */
void ProjectSmackTransform(SMACK *effect, float dt)
{
    float lifeLeft = effect->tStart + effect->dtLifetime - g_2dded0[0];
    float step = g_2dded0[1];
    float timeLeft = lifeLeft < step ? step : lifeLeft;
    EvaluateBezierPos__FfffP6VECTORN63(timeLeft, step, 1.0f, effect->posCamera, effect->field_0x90, effect->flight->posEnd,
                                       effect->flight->velocityEnd, &effect->posCamera, &effect->field_0x90, 0);
    effect->posPrev = effect->pos;
    effect->pos = ConvertCmScreenToWorld(B_002DDF40, effect->posCamera);
}
