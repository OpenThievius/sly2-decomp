#include "sw.h"
#include "jt.h"
extern SW B_003DD490;
/* The loot object GiveJtLoot leases: its thief at 0x160, as Crfodb_OnGrab reads it. */
struct LOOT { u8 unknown_0x0[0x160]; JT *pjt; };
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
                ploot->pjt = pjt;
                SetLootState(ploot, 6);
                SetLootState(ploot, 4);
            }
        }
    }
}
