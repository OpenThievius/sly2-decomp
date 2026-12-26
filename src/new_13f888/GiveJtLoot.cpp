#include "sw.h"
#include "jt.h"
#include "loot.h"
extern SW B_003DD490;
extern "C" int LootId(LOOT *);
extern "C" void DropJtLoot(JT *);
extern "C" LO *PloLeaseCloneObject(void *, int);
extern "C" void SelectLootDef(LOOT *, int);
extern "C" void SetLootState(LOOT *, int);
void GiveJtLoot(JT *pjt, int id)
{
    LOOT *held = pjt->plootHeld;
    if (held == 0 || LootId(held) != id) {
        DropJtLoot(pjt);
        if (id != -1) {
            if (B_003DD490.ppool != 0) {
                LOOT *ploot = (LOOT *)PloLeaseCloneObject(B_003DD490.ppool, 1);
                SelectLootDef(ploot, id);
                ploot->idThief = (s32)(sptr)pjt;
                SetLootState(ploot, 6);
                SetLootState(ploot, 4);
            }
        }
    }
}
