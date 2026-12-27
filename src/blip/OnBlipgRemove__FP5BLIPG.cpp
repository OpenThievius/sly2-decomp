// SPDX-License-Identifier: GPL-3.0-or-later
#include "blip.h"
extern DL B_002DEAF0; /* the particle systems to delete at the end of the frame */
void RemoveBlip(BLIP *blip);
struct LO;
extern "C" void RemoveLoHierarchy(LO *plo);
struct LO;
extern "C" void func_001A57A8(LO *lo);
struct LO;
extern "C" void func_001A53E0(LO *lo);
struct DL;
extern "C" void AppendDlEntry(DL *pdl, void *pv);

/* Takes a particle system out of the world: detaches its chunks and queues it for deletion. */
void OnBlipgRemove(BLIPG *blipg)
{
    DLI iterator;
    PushDli(&iterator, &blipg->dlBlips);
    BLIP *blip;
    for (blip = (BLIP *)PvStep(&iterator); blip != 0; blip = (BLIP *)PvStep(&iterator))
        RemoveBlip(blip);
    RemoveLoHierarchy(blipg);
    func_001A57A8(blipg);
    if (blipg->psoParent == 0)
        func_001A53E0(blipg);
    AppendDlEntry(&B_002DEAF0, blipg);
    PopDli(&iterator);
}
