/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "stepguard.h"
#include "hitfx.h"
#include "sw.h"
#include "clock.h"
extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
struct LO;
void PhitfxSpawn_156548(HITFXDEF *pdef, QW pos, LO *ploTarget, HITFX **pphitfx);
struct LO;
HITFX *PhitfxSpawn(HITFXDEF *pdef, QW pos, LO *ploTarget);
extern SW B_003DD490;
extern float D_002C3DB8;
void func_0020B140(STEPGUARD *guard, LO *target)
{
    QW position = PosLoWorld(target);
    HITFX *effect = 0;
    if (guard->phitfxdef != 0) {
        PhitfxSpawn_156548(guard->phitfxdef, PosLoWorld(guard), guard, &effect);
    } else {
        effect = PhitfxSpawn(B_003DD490.phitfxdef2C6, PosLoWorld(guard), guard);
    }
    effect->targetPos = position;
    effect->source = target;
    effect->level = 4;
    guard->tMin = g_2dded0.t + D_002C3DB8;
}
}
