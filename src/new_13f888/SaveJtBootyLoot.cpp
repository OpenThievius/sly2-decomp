// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "gamesave.h"
#include "jt.h"
#include "savevars.h"
extern "C" {
extern "C" CRef SetSaveValueByName(const CRef &value, const char *first, ...);
extern const char RO_002A4DB0[];
}
/* Stores a loot id in the save slot of the player's booty (when the level has one) and clears the player's own loot variable.
   Returns the booty's save path. */
extern "C" SAVEPATH *SaveJtBootyLoot(JT *self, int idLoot)
{
    SAVEPATH *ppath = PpathFindBootyOid(self->oid);
    if (ppath != 0) {
        g_savedata.SetInt(ppath, idLoot);
    }
    {
        CRef refOld = SetSaveValueByName(CRef(-1, TAGK_S32), self->Slot103(), RO_002A4DB0, 0);
    }
    return ppath;
}
