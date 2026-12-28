// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "sw.h"
#include "gamesave.h"
#include "jt.h"
#include "loot.h"
#include "crfodb.h"
#include "stackframe.h"
#include "savevars.h"
#include "button_po_api.h"
#include "new_1d7780_api.h"
extern "C" {
extern "C" CRef SetSaveValueByName(const CRef &value, const char *first, ...);
int IdCurrentLevel(void);
int LootId(LOOT *);
int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
int memcmp(const void *, const void *, unsigned int);
int sprintf(char *, const char *, ...);
extern SW g_sw;
extern const char RO_002A4D50[], RO_002A4DB0[], RO_002A4DC0[], RO_002A4DC8[];
}
/* Keeps the save in step with the loot the player carries. LOOTSAVE_SWAP: the player swaps loot with a crate (the crate's slot takes
   the player's loot or the player's id, the booty's slot is cleared when the crate was empty). LOOTSAVE_DELIVER: the loot is delivered
   (the booty's slot is cleared and the delivery count of that booty goes up). LOOTSAVE_DROP: the held loot is tied again to the crate
   whose object id ends the booty's save path. GetSaveValueByName and SetSaveValueByName take a terminating 0. */
extern "C" void UpdateJtLootSave(JT *self, int mode, CRFODB *pcrfodb)
{
    char frame[0x10];
    CStackFrame_Construct(frame);
    switch (mode) {
    case LOOTSAVE_SWAP: {
        CRef result = SetSaveValueByName(CRef(pcrfodb->ploot != 0 ? LootId(pcrfodb->ploot) : -1, TAGK_S32), self->Slot103(), RO_002A4DB0, 0);
        if (self->plootHeld != 0) {
            if (pcrfodb->ploot == 0) {
                SAVEPATH *ppathBooty = PpathFindBootyOid(self->oid);
                g_savedata.SetInt(ppathBooty, -1);
            }
            SAVEPATH *ppath = PpathCrfodbLoot(pcrfodb);
            g_savedata.SetInt(ppath, LootId(self->plootHeld));
        } else {
            g_savedata.SetInt(PpathCrfodbLoot(pcrfodb), self->oid);
        }
        break;
    }
    case LOOTSAVE_DELIVER: {
        SAVEPATH *ppathBooty = PpathFindBootyOid(self->oid);
        if (ppathBooty != 0) {
            g_savedata.SetInt(ppathBooty, -1);
        }
        CRef result = SetSaveValueByName(CRef(-1, TAGK_S32), self->Slot103(), RO_002A4DB0, 0);
        int idLoot = self->plootHeld->plootdefSel->field_0x4;
        if (idLoot != -1) {
            char buffer[0x20];
            sprintf(buffer, RO_002A4D50, idLoot);
            result = GetSaveValueByName(RO_002A4DC0, RO_002A4DC8, buffer, 0);
            result = SetSaveValueByName(CRef(result.m_tag.m_n + 1, TAGK_S32), RO_002A4DC0, RO_002A4DC8, buffer, 0);
        }
        break;
    }
    case LOOTSAVE_DROP: {
        SAVEPATH *ppath = SaveJtBootyLoot(self, LootId(self->plootHeld));
        int level = IdCurrentLevel();
        if (ppath != 0 && level != -1) {
            SAVEPATH *ppathLevel = PsavepathFromLevelRow(level);
            int fMatch = 0;
            if (ppathLevel->csym >= 4) {
                if (memcmp(ppath->asymid, ppathLevel->asymid, 8) == 0)
                    fMatch = 1;
            }
            if (fMatch != 0) {
                CRFODB *apcrfodb[8];
                int count = CploFindSwObjectsByClass(&g_sw, 5, 0x25, 0, 0xF, (LO **)apcrfodb);
                for (int index = 0; index < count; index++) {
                    if (apcrfodb[index]->oid == ppath->asymid[6]) {
                        self->plootHeld->pguard = apcrfodb[index];
                        break;
                    }
                }
            }
        }
        break;
    }
    }
    CStackFrame_Destructor(frame, 2);
}
