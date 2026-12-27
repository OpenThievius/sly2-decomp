// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "dl.h"
#include "sw.h"
#include "rip.h"

#define CLASS_ID_RIPG 0x57

extern SW B_003DD490;
struct SO;
extern "C" void RemoveSoLoHierarchy(SO *pso);
struct LO;
extern "C" void func_001A57A8(LO *lo);
struct LO;
extern "C" void func_001A53E0(LO *lo);
struct SL;
extern "C" SL *PdlFromSwCid(SW *psw, s32 cid);
struct SL;
extern "C" void RemoveSlEntry(SL *list, void *entry);
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);

/* Takes an effect owner out of the world: its effects, its contact record and its entry in the class list, then frees its slot. */
void ReleaseEffectOwner(RIPG *owner)
{
    DLI iterator;
    PushDli(&iterator, &owner->rips);
    for (RIP *effect = (RIP *)PvStep(&iterator); effect != 0; effect = (RIP *)PvStep(&iterator))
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
