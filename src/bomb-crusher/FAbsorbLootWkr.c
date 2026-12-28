/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "loot.h"

struct SO;
struct WKR;
int FAbsorbSoWkr(struct SO *, struct WKR *wkr);
void SetLootState(struct LOOT *ploot, int state);

s32 FAbsorbLootWkr(struct LOOT *loot, struct WKR *wkr) {
    if ((FAbsorbSoWkr((struct SO *)loot, wkr) == 0) || (loot->state != LOOTS_DROPPED)) {
        return 0;
    }
    SetLootState(loot, LOOTS_GONE);
    return 1;
}
