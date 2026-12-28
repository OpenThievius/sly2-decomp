// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "loot.h"
#include "crfodb.h"
extern "C" {
s32 FIsLoInWorld(LO *lo);
void SetLootState(LOOT *, s32);
/* A dropped loot disappears; if the guard it came from is still in the world, he carries it again. */
void ReturnLootToGuard(LOOT *ploot, int unused) {
    if (ploot->state == LOOTS_DROPPED) {
        CRFODB *pguard = ploot->pguard;
        ploot->pguard = 0;
        LOOTDEF *plootdefSel = ploot->plootdefSel;
        SetLootState(ploot, LOOTS_GONE);
        if (pguard != 0 && FIsLoInWorld(pguard) != 0) {
            ploot->pguard = pguard;
            ploot->plootdefSel = plootdefSel;
            SetLootState(ploot, LOOTS_CARRIED);
        }
    }
}
}
