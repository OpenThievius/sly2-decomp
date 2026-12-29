// SPDX-License-Identifier: GPL-3.0-or-later
#include "coin.h"

extern "C" {
void ClearCoinLootDef(struct COIN *coin);

void AddCoinLootDef(COIN *coin, s32 id, s32 lootkc) {
    ClearCoinLootDef(coin);
    s32 iloot = coin->cloot;
    if (iloot < COIN_LOOT_MAX) {
        coin->cloot = iloot + 1;
        COINLOOTDEF *ploot = &coin->aloot[iloot];
        coin->cur = ploot;
        ploot->lootkc = lootkc;
        ploot->cmesh = 0;
        ploot->field_0x14 = -1;
        ploot->field_0x18 = -1;
        ploot->id = id;
    }
}

}
