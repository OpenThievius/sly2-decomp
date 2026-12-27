// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "blip.h"
#include "factory.h"
extern char D_002CB5D8; /* BLIPG's vtable: game data, so it is stored as a pointer */

#define CLASS_ID_BLIPG 0x1C
extern "C" {
struct SLOTHEAP;
char *PvAllocSlotheapImpl(SLOTHEAP *pslotheap);
struct SL;
struct SW;
SL *PdlFromSwCid(SW *psw, s32 cid);
struct SL;
void AppendSlEntry(SL *psl, void *pv);
}

/* Takes a cleared particle system from its slot heap, puts it on its class's list and initializes it; 0 when no slot is free. */
BLIPG *AcquireParticleSystem(SW *world)
{
    if (world->slotheapBlipg.pslotFree == 0) {
        if (world->slotheapBlipg.pblockCur != 0)
            return 0;
    }
    BLIPG *blipg = (BLIPG *)PvAllocSlotheapImpl(&world->slotheapBlipg);
    memset(blipg, 0, sizeof(BLIPG));
    NEWBASIC *basic = (NEWBASIC *)blipg;
    basic->field_0x0 = 0;
    basic->psidebag = 0;
    basic->pvtbl = &D_002CB5D8;
    for (int remaining = 31; remaining != -1; remaining--) {
    }
    AppendSlEntry(PdlFromSwCid(world, CLASS_ID_BLIPG), blipg);
    blipg->Init();
    blipg->AddHierarchy();
    blipg->PostLoad();
    return blipg;
}
