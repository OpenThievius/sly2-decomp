// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"

/* where an effect's flight in camera space ends, and its velocity there (the first words of its flight block) */
struct SMACKFLIGHT { QW posEnd; QW velocityEnd; };

/* an effect in camera space: rip.h's RIP and its own words from 0xF0 */
struct SMACK {
    u8 unknown_0x0[0x14];
    /* 0x14 */ float start;
    /* 0x18 */ float lifetime;
    u8 unknown_0x1C[0x54];
    /* 0x70 */ QW pos;
    /* 0x80 */ QW posPrev;
    /* 0x90 */ QW velocity;
    u8 unknown_0xA0[0x50];
    /* 0xF0 */ SMACKFLIGHT *flight;
    u8 unknown_0xF4[0xC];
    /* 0x100 */ QW posCamera;
};
extern "C" {
extern float g_2dded0[2]; /* the clock: the time, then the step */
extern char B_002DDF40[]; /* the camera */
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, void *);
QW ConvertCmScreenToWorld(void *, QW);
}

/* Steers the effect in camera space to the end of its flight in the life it has left, and puts it there in the world. */
void ProjectSmackTransform(SMACK *effect, float dt)
{
    float lifeLeft = effect->start + effect->lifetime - g_2dded0[0];
    float step = g_2dded0[1];
    float timeLeft = lifeLeft < step ? step : lifeLeft;
    EvaluateBezierPos__FfffP6VECTORN63(timeLeft, step, 1.0f, effect->posCamera, effect->velocity, effect->flight->posEnd,
                                       effect->flight->velocityEnd, &effect->posCamera, &effect->velocity, 0);
    effect->posPrev = effect->pos;
    effect->pos = ConvertCmScreenToWorld(B_002DDF40, effect->posCamera);
}
