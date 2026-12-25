// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "dl.h"
#include "sw.h"
#include "rip.h"

#define CLASS_ID_RIPG 0x57

extern SW B_003DD490;
extern "C" void RemoveRip(RIP *);
extern "C" void RemoveSoLoHierarchy(RIPG *);
extern "C" void FreeSwPoxa(SW *, OXA *);
extern "C" void func_001A57A8(RIPG *);
extern "C" void func_001A53E0(RIPG *);
extern "C" void *PdlFromSwCid(SW *, int);
extern "C" void RemoveSlEntry(void *, RIPG *);
extern "C" void FreeSlotheapPv(void *, RIPG *);

/* Takes an effect owner out of the world: its effects, its contact record and its entry in the class list, then frees its slot. */
void ReleaseEffectOwner(RIPG *owner)
{
    DLI iterator;
    PushDli(&iterator, &owner->rips);
    RIP *effect;
    for (effect = (RIP *)PvStep(&iterator); effect != 0; effect = (RIP *)PvStep(&iterator))
        RemoveRip(effect);
    if ((PRIPG *)owner == B_003DD490.pripgCached)
        B_003DD490.pripgCached = 0;
    RemoveSoLoHierarchy(owner);
    if (owner->poxa != 0) {
        FreeSwPoxa(&B_003DD490, owner->poxa);
        owner->poxa = 0;
    }
    func_001A57A8(owner);
    RemoveSlEntry(PdlFromSwCid(&B_003DD490, CLASS_ID_RIPG), owner);
    if (owner->psoParent == 0)
        func_001A53E0(owner);
    FreeSlotheapPv(&B_003DD490.slotheapRipg, owner);
    PopDli(&iterator);
}
