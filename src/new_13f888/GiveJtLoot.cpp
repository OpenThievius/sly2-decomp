// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "jt.h"
#include "loot.h"
extern SW B_003DD490;
extern "C" int LootId(LOOT *);
extern "C" void DropJtLoot(JT *);
extern "C" LO *PloLeaseCloneObject(void *, int);
extern "C" void SelectLootDef(LOOT *, int);
extern "C" void SetLootState(LOOT *, int);
extern "C" void GiveJtLoot(JT *pjt, int idLoot)
{
    LOOT *held = pjt->plootHeld;
    if (held == 0 || LootId(held) != idLoot) {
        DropJtLoot(pjt);
        if (idLoot != -1 && B_003DD490.ppool != 0) {
            LOOT *ploot = (LOOT *)PloLeaseCloneObject(B_003DD490.ppool, 1);
            SelectLootDef(ploot, idLoot);
            ploot->pjt = pjt;
            SetLootState(ploot, LOOTS_GIVEN);
            SetLootState(ploot, LOOTS_HELD);
        }
    }
}
