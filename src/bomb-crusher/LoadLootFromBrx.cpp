// SPDX-License-Identifier: GPL-3.0-or-later
#include "loot.h"
#include "alloc.h"
#include "stackframe.h"
extern "C" void *AllocateZeroedBackMemory(ALLOCREQ *);
extern "C" void CSo_LoadFromBrx(SO *pso, BufferedStream *pbis);
extern "C" void ClearLootDefSelection(struct LOOT *loot);
extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
/* The definitions are read into a scratch table with room for LOOTDEF_MAX of them, then copied to the world at their count. */
extern "C" void LoadLootFromBrx(LOOT *ploot, BufferedStream *pbis)
{
    CSTACKFRAME frame;
    CStackFrame_Construct(&frame);
    ALLOCREQ req;
    ALLOCREQ *preq = &req;
    req.cb = LOOTDEF_MAX * sizeof(LOOTDEF);
    preq->cbAlign = 0x10;
    ploot->alootdef = (LOOTDEF *)AllocateZeroedBackMemory(preq);
    CSo_LoadFromBrx(ploot, pbis);
    ClearLootDefSelection(ploot);
    req.cb = ploot->clootdef * sizeof(LOOTDEF);
    preq->cbAlign = 0x10;
    ploot->alootdef = (LOOTDEF *)PvAllocSwCopyImpl__FiPv(preq, ploot->alootdef);
    CStackFrame_Destructor(&frame, 2);
}
