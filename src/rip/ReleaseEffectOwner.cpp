// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sly2.h"
#include "dl.h"
#include "sw.h"
#include "rip.h"

#define CLASS_ID_RIPG 0x57

extern SW g_sw;
struct SO;
extern "C" void RemoveSoLoHierarchy(SO *pso);
struct LO;
extern "C" void UnlinkLo(LO *lo);
struct LO;
extern "C" void FreeLoRoot(LO *lo);
struct SL;
extern "C" SL *PdlFromSwCid(SW *psw, s32 cid);
struct SL;
extern "C" void RemoveSlEntry(SL *list, void *entry);

/* Takes an effect owner out of the world: its effects, its contact record and its entry in the class list, then frees its slot. */
extern "C" void ReleaseEffectOwner(RIPG *owner)
{
    DLI iterator;
    PushDli(&iterator, &owner->rips);
    for (RIP *effect = (RIP *)PvStep(&iterator); effect != 0; effect = (RIP *)PvStep(&iterator))
        RemoveRip(effect);
    if ((PRIPG *)owner == g_sw.pripgCached)
        g_sw.pripgCached = 0;
    RemoveSoLoHierarchy(owner);
    if (owner->poxa != 0) {
        FreeSwPoxa(&g_sw, owner->poxa);
        owner->poxa = 0;
    }
    UnlinkLo(owner);
    RemoveSlEntry(PdlFromSwCid(&g_sw, CLASS_ID_RIPG), owner);
    if (owner->psoParent == 0)
        FreeLoRoot(owner);
    FreeSlotheapPv(&g_sw.slotheapRipg, owner);
    PopDli(&iterator);
}
