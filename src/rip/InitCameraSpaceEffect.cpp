/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "ripkinds.h"
struct CM;

extern "C" float GRandInRange(float, float);
extern "C" QW ConvertCmWorldToScreen(CM *, QW);
extern CM B_002DDF40;
extern QW D_002BBB50;    /* (1, 0, 0, 0): opaque for its whole life */
extern float D_002C2000; /* its life in seconds */

static inline void SetVelocity(VECTOR *velocity, float x, float y, float z)
{
    velocity->x = x;
    velocity->y = y;
    velocity->z = z;
}

/* Starts an effect that flies in camera space (SMACK) from `pos`, with a random velocity from its flight's range. */
extern "C" void InitCameraSpaceEffect(SMACK *effect, QW pos, float scale, SO *target)
{
    InitEffect(effect, pos, scale, target);
    SMACKFLIGHT *flight = effect->flight;
    effect->posCamera = ConvertCmWorldToScreen(&B_002DDF40, pos);
    float velocityX = GRandInRange(flight->velocityMin[0], flight->velocityMax[0]);
    float velocityY = GRandInRange(flight->velocityMin[1], flight->velocityMax[1]);
    float velocityZ = GRandInRange(flight->velocityMin[2], flight->velocityMax[2]);
    SetVelocity((VECTOR *)&effect->field_0x90, velocityX, velocityY, velocityZ);
    effect->dtLifetime = D_002C2000;

    effect->field_0x30 = D_002BBB50;
    *(QW *)&effect->radius = flight->sizeCurve;
}
