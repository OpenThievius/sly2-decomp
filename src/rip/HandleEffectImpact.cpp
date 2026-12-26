// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "rip.h"
#include "ripkinds.h"
#include "geom.h"

#define CLASS_ID_LIQUID_VOLUME 0x59



extern "C" int FIsBasicDerivedFrom(void *object, int classId);
extern "C" void RemoveRip(RIP *effect);
extern "C" void *AttachHitMarkEffect(RIP *, ALO *, SO *, QW, QW);
extern int D_002C1F70[]; /* the classes a projectile passes through */

/* A projectile that hits something leaves a hit mark on it (not on a liquid volume) and is removed. */
int HandleEffectImpact(FLYING *effect, GEOM *shape, QW pos, QW normal)
{
    for (unsigned index = 0; index < 1; index++) {
        if (FIsBasicDerivedFrom(shape->pso, D_002C1F70[index]))
            return 0;
    }
    if (!FIsBasicDerivedFrom(shape->pso, CLASS_ID_LIQUID_VOLUME))
        AttachHitMarkEffect(effect, effect->hitMarkObject, (SO *)shape->pxf, pos, normal);
    RemoveRip(effect);
    return 1;
}
