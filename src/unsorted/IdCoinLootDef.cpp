// SPDX-License-Identifier: GPL-3.0-or-later
// 0x1C7A40 GetCoinLootDefId
#include "coin.h"
extern "C" int IdCoinLootDef(COIN *coin)
{
    int defId = -1;
    if (coin->cur != 0) {
        defId = coin->cur->id;
    }
    return defId;
}
