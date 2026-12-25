// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "blip.h"
/* BLIPG's first words as retail's allocator writes them: BASIC's two cleared fields, then the vtable pointer (a class's constructor
   would set it; the vtable at 0x2CB5D8 is game data, so it is stored as a pointer) */
struct BLIPGHEAD {
    s32 field_0x0;
    s32 field_0x4;
    s32 field_0x8;
    void *pvtable;
};
extern char D_002CB5D8; /* BLIPG's vtable */

#define CLASS_ID_BLIPG 0x1C
extern "C" {
void *PvAllocSlotheapImpl(SLOTHEAP *);
void *PdlFromSwCid(SW *, int);
void AppendSlEntry(void *, void *);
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
    BLIPGHEAD *head = (BLIPGHEAD *)blipg;
    head->field_0x0 = 0;
    head->field_0x4 = 0;
    head->pvtable = &D_002CB5D8;
    int remaining = 31;
    do {
    } while (--remaining != -1);
    AppendSlEntry(PdlFromSwCid(world, CLASS_ID_BLIPG), blipg);
    blipg->Init();
    blipg->AddHierarchy();
    blipg->PostLoad();
    return blipg;
}
