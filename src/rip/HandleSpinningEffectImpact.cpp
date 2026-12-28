// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "geom.h"
#include "so.h"
#include "oxa.h"

#define CLASS_ID_PO 0x32
#define CLASS_ID_LIQUID_VOLUME 0x59

#include "rip.h"
#include "vu.h"
struct VU_VECTOR;

extern "C" {
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int HandleEffectContact(RIP *effect, GEOM *shape, VU_VECTOR pos, VU_VECTOR normal);
}

/* A spinning piece passes through playable objects, ends in a liquid volume and bounces off the rest. */
extern "C" int HandleSpinningEffectImpact(RIP *effect, GEOM *shape, QW pos, QW normal)
{
    void *owner = shape->pso->poxa->owner;
    if (FIsBasicDerivedFrom((BASIC *)owner, CLASS_ID_PO))
        return 0;
    if (FIsBasicDerivedFrom((BASIC *)owner, CLASS_ID_LIQUID_VOLUME)) {
        RemoveRip(effect);
        return 1;
    }
    return HandleEffectContact(effect, shape, pos, normal);
}
