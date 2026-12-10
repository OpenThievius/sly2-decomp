// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "gamesave.h"
#include "jt.h"
extern "C" {
CRef func_001D8B20(const CRef &value, const char *first, ...);
SAVEPATH *PpathFindBootyOid(int oid);
extern const char RO_002A4DB0[];
}
/* Stores a loot id in the save slot of the player's booty (when the level has one) and clears the player's own loot variable.
   Returns the booty's save path. */
extern "C" SAVEPATH *func_00143AF0(JT *self, int idLoot)
{
    SAVEPATH *ppath = PpathFindBootyOid(self->oid);
    if (ppath != 0) {
        B_003D4A60.SetInt(ppath, idLoot);
    }
    {
        /* the previous value comes back by value and dies after the argument (retail destroys the argument first) */
        CRef refOld = func_001D8B20(CRef(-1, TAGK_S32), self->Slot103(), RO_002A4DB0, 0);
    }
    return ppath;
}
