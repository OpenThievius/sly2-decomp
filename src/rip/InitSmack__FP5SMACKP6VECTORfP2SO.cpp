/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "rip.h"
struct CM;

/* the flight an effect in camera space is given (dprize.h's RIPHUDSPOTPARAM); only the words read here */
struct SMACKFLIGHT {
    u8 unknown_0x0[0x20];
    /* 0x20 */ float velocityMin[3]; /* the range of its random start velocity */
    u8 unknown_0x2C[0x4];
    /* 0x30 */ float velocityMax[3];
    u8 unknown_0x3C[0x14];
    /* 0x50 */ QW sizeCurve;
};

/* the RIP's words written here, by the types they are written as */
struct SMACKWORDS {
    u8 unknown_0x0[0x18];
    float lifetime;
    u8 unknown_0x1C[0x4];
    QW sizeCurve;
    QW opacityCurve;
    u8 unknown_0x40[0x50];
    struct VELOCITY { float x, y, z; } velocity;
    u8 unknown_0x9C[0x54];
    SMACKFLIGHT *flight;
    u8 unknown_0xF4[0xC];
    QW posCamera; /* its place in camera space (RenderSmack, ProjectSmackTransform) */
};

extern "C" float GRandInRange(float, float);
extern "C" QW ConvertCmWorldToScreen(CM *, QW);
extern CM B_002DDF40;
extern QW D_002BBB50;    /* (1, 0, 0, 0): opaque for its whole life */
extern float D_002C2000; /* its life in seconds */

static inline void SetVelocity(SMACKWORDS::VELOCITY *velocity, float x, float y, float z)
{
    velocity->x = x;
    velocity->y = y;
    velocity->z = z;
}

/* Starts an effect that flies in camera space (SMACK) from `pos`, with a random velocity from its flight's range. */
extern "C" void InitSmack__FP5SMACKP6VECTORfP2SO(SMACKWORDS *effect, QW pos, float scale, SO *target)
{
    InitRip__FP3RIPP6VECTORfP2SO((RIP *)effect, pos, scale, target);
    SMACKFLIGHT *flight = effect->flight;
    effect->posCamera = ConvertCmWorldToScreen(&B_002DDF40, pos);
    float velocityX = GRandInRange(flight->velocityMin[0], flight->velocityMax[0]);
    float velocityY = GRandInRange(flight->velocityMin[1], flight->velocityMax[1]);
    float velocityZ = GRandInRange(flight->velocityMin[2], flight->velocityMax[2]);
    SetVelocity(&effect->velocity, velocityX, velocityY, velocityZ);
    effect->lifetime = D_002C2000;

    effect->opacityCurve = D_002BBB50;
    effect->sizeCurve = flight->sizeCurve;
}
