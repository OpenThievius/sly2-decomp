// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "geom.h"
#include "so.h"
#include "oxa.h"

#define CLASS_ID_PO 0x32
#define CLASS_ID_LIQUID_VOLUME 0x59

struct RIP;
extern "C" {
int FIsBasicDerivedFrom(void *, int);
void RemoveRip(RIP *);
int FBounceRip__FP3RIPP2SOP6VECTORT2(RIP *, GEOM *, QW, QW);
}

/* A spinning piece passes through playable objects, ends in a liquid volume and bounces off the rest. */
extern "C" int FBounceShrapnel(RIP *effect, GEOM *shape, QW pos, QW normal)
{
    void *owner = shape->pso->poxa->owner;
    if (FIsBasicDerivedFrom(owner, CLASS_ID_PO))
        return 0;
    if (FIsBasicDerivedFrom(owner, CLASS_ID_LIQUID_VOLUME)) {
        RemoveRip(effect);
        return 1;
    }
    return FBounceRip__FP3RIPP2SOP6VECTORT2(effect, shape, pos, normal);
}
