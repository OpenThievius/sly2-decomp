/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "loot.h"

s32 FAbsorbSoWkr();
void SetLootState(struct LOOT *, s32);

s32 FAbsorbLootWkr(struct LOOT *loot) {
    if ((FAbsorbSoWkr() == 0) || (loot->state != 5)) {
        return 0;
    }
    SetLootState(loot, 0);
    return 1;
}
