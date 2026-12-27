// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "loot.h"
extern "C" int LootId(LOOT *ploot)
{
    LOOTDEF *plootdef = ploot->plootdefSel;
    int id = -1;
    if (plootdef != 0) {
        id = plootdef->id;
    }
    return id;
}
