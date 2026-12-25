// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "rip.h"

#define CLASS_ID_LIQUID_VOLUME 0x59

/* the words of the shape hit that are read here (GEOM, geom.h): the transform it follows and the object it belongs to */
struct BOUNCEHIT { char *transform; char *owner; };

/* a FLYING RIP keeps the object its hit mark shows after the RIP (PostFlyingEmit) */
struct FLYING : RIP {
    ALO *hitMarkObject;
};

extern "C" int FIsBasicDerivedFrom(void *object, int classId);
extern "C" void RemoveRip(RIP *effect);
extern "C" void *CreateStuck__FP3RIPP3ALOP2SOP6VECTORT3PP5STUCK(RIP *, ALO *, SO *, QW, QW);
extern int D_002C1F70[]; /* the classes a projectile passes through */

/* A projectile that hits something leaves a hit mark on it (not on a liquid volume) and is removed. */
int FBounceFlying__FP6FLYINGP2SOP6VECTORT2(FLYING *effect, BOUNCEHIT *shape, QW pos, QW normal)
{
    for (unsigned index = 0; index < 1; index++) {
        if (FIsBasicDerivedFrom(shape->owner, D_002C1F70[index]))
            return 0;
    }
    if (!FIsBasicDerivedFrom(shape->owner, CLASS_ID_LIQUID_VOLUME))
        CreateStuck__FP3RIPP3ALOP2SOP6VECTORT3PP5STUCK(effect, effect->hitMarkObject, (SO *)shape->transform, pos, normal);
    RemoveRip(effect);
    return 1;
}
