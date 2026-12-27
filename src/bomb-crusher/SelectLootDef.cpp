// SPDX-License-Identifier: GPL-3.0-or-later
#include "loot.h"
/* selects the definition with this id, the first one when there is none */
extern "C" void SelectLootDef(LOOT *ploot, int id)
{
    for (int ilootdef = 0; ilootdef < ploot->clootdef; ilootdef++) {
        if (id == ploot->alootdef[ilootdef].id) {
            ploot->plootdefSel = &ploot->alootdef[ilootdef];
            return;
        }
    }
    ploot->plootdefSel = ploot->alootdef;
}
