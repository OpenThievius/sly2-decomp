// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ripkinds.h"
#include "clock.h"
#include "cm.h"

extern "C" {
void EvaluateBezierPos__FfffP6VECTORN63(float dtTotal, float dtElapsed, float timeScale, QW pos0, QW velocity0, QW pos1, QW velocity1, QW *pos, QW *velocity, QW *acceleration);
QW ConvertCmScreenToWorld(CM *, QW);
}

/* Steers the effect in camera space to the end of its flight in the life it has left, and puts it there in the world. */
void ProjectSmackTransform(SMACK *effect, float dt)
{
    float lifeLeft = effect->tStart + effect->dtLifetime - g_2dded0.t;
    float step = g_2dded0.dt;
    float timeLeft = lifeLeft < step ? step : lifeLeft;
    EvaluateBezierPos__FfffP6VECTORN63(timeLeft, step, 1.0f, effect->posCamera, effect->velocity, effect->flight->posEnd,
                                       effect->flight->velocityEnd, &effect->posCamera, &effect->velocity, 0);
    effect->posPrev = effect->pos;
    effect->pos = ConvertCmScreenToWorld(&B_002DDF40, effect->posCamera);
}
