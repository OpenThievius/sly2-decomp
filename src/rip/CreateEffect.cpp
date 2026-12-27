// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "rip.h"
#include "sw.h"
void AddRipRef(RIP *);
void AppendDlEntry(DL *pdl, void *pv);
extern "C" {
RIPG *PripgNew(void *, int);
char *PvAllocSlotheapImpl(SLOTHEAP *pslotheap);
RIP *ConstructEffectOfKind(void *, int);
struct DL;
extern char B_003DD490[];
}

/* Makes an effect of a kind and adds it to an owner, the world's shared one when none is given; 0 when there is no room. */
RIP *CreateEffect(SW *world, int kind, RIPG *owner)
{
    if (owner == 0) {
        owner = PripgNew(B_003DD490, 0);
        if (owner == 0)
            return 0;
    }
    void *slot = PvAllocSlotheapImpl(&world->slotheapRip);
    if (slot != 0) {
        RIP *effect = ConstructEffectOfKind(slot, kind);
        effect->pripg = owner;
        AppendDlEntry(&owner->rips, effect);
        AddRipRef(effect);
        return effect;
    }
    return 0;
}
