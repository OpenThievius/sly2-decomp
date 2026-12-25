// SPDX-License-Identifier: GPL-3.0-or-later
#include "vu0inline.h"
#include "sly2.h"
#include "ps2inline.h"
extern "C" {
void func_001CE9B8();
float GRandInRange(float, float);
extern float g_2c1f78[]; /* the range of the factor on its life */
extern float g_2c1f80[]; /* the spin over its speed, a quadratic */
extern float g_2bbb60[]; /* the range 0 to 1 */
}

/* the words of the spawn record (emitter.h's EMITB) this kind keeps its own meaning for */
struct EMITB { u8 unknown_0x0[0xF0]; float radius, restitution, friction; };

/* a spinning effect: a RIP (rip.h) and, from 0xF0, how it bounces (FBounceRip) */
struct SHRAPNEL {
    u8 unknown_0x0[0x18];
    /* 0x18 */ float lifetime;
    u8 unknown_0x1C[0x74];
    /* 0x90 */ QW velocity;
    u8 unknown_0xA0[0x30];
    /* 0xD0 */ float spin[3];
    u8 unknown_0xDC[0x14];
    /* 0xF0 */ float radius, restitution, friction;
};

/* Gives a spinning effect a random life, the record's bounce and a random spin that grows with its speed. */
void PostShrapnelEmit(SHRAPNEL *effect, EMITB *record)
{
    func_001CE9B8();
    effect->lifetime = effect->lifetime * GRandInRange(g_2c1f78[0], g_2c1f78[1]);
    float speed = LaneX(SqrtX(SquaredLength(effect->velocity)));
    effect->radius = record->radius;
    effect->restitution = record->restitution;
    effect->friction = record->friction;
    float low = g_2bbb60[0];
    float high = g_2bbb60[1];
    float spinFraction = g_2c1f80[0] + speed * (g_2c1f80[1] + speed * g_2c1f80[2]);
    if (spinFraction < low)
        spinFraction = low;
    else if (high < spinFraction)
        spinFraction = high;
    float spinMax = spinFraction * 10.0f;
    for (int axis = 0; axis < 3; axis++)
        effect->spin[axis] = GRandInRange(-spinMax, spinMax);
}
