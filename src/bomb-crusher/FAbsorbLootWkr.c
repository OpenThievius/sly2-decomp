/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "loot.h"

s32 FAbsorbSoWkr();
void SetLootState(struct LOOT *, s32);

s32 FAbsorbLootWkr(struct LOOT *loot) {
    if ((FAbsorbSoWkr() == 0) || (loot->state != LOOTS_DROPPED)) {
        return 0;
    }
    SetLootState(loot, LOOTS_GONE);
    return 1;
}
