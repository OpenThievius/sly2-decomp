// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
#include "loot.h"
extern "C" {
void SetLootState(LOOT *, int);
struct CRFODB;
void UpdateJtLootSave(JT *self, int mode, CRFODB *pcrfodb);

void DeliverJtLoot(JT *pjt) {
    if (pjt->plootHeld != 0) {
        UpdateJtLootSave(pjt, LOOTSAVE_DELIVER, 0);
        SetLootState(pjt->plootHeld, LOOTS_GONE);
    }
}

}
