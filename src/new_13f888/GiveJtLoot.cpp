// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "jt.h"
#include "loot.h"
extern SW g_sw;
extern "C" int LootId(LOOT *);
extern "C" void DropJtLoot(JT *);
struct CLONEPOOL;
extern "C" LO *PloLeaseCloneObject(CLONEPOOL *ppool, int fTakeInWorld);
extern "C" void SelectLootDef(LOOT *, int);
extern "C" void SetLootState(LOOT *, int);
extern "C" void GiveJtLoot(JT *pjt, int idLoot)
{
    LOOT *held = pjt->plootHeld;
    if (held == 0 || LootId(held) != idLoot) {
        DropJtLoot(pjt);
        if (idLoot != -1 && g_sw.ppool != 0) {
            LOOT *ploot = (LOOT *)PloLeaseCloneObject((CLONEPOOL *)g_sw.ppool, 1);
            SelectLootDef(ploot, idLoot);
            ploot->pjt = pjt;
            SetLootState(ploot, LOOTS_GIVEN);
            SetLootState(ploot, LOOTS_HELD);
        }
    }
}
