// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
#include "loot.h"
extern "C" {
void SetLootState(LOOT *, int);
void UpdateJtLootSave(JT *, int, int);

void DropJtLoot(JT *pjt) {
    if (pjt->plootHeld != 0) {
        UpdateJtLootSave(pjt, LOOTSAVE_DROP, 0);
        SetLootState(pjt->plootHeld, LOOTS_DROPPED);
    }
}

}
