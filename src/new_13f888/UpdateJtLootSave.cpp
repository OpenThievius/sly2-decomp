// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "sw.h"
#include "gamesave.h"
#include "jt.h"
#include "loot.h"
#include "crfodb.h"
/* a save path: the count of symbols and the symbol ids (PpathVaultFlag has the same record; the ids are read unsigned here) */
struct SAVEPATH { int csym; u16 *asym; };
extern "C" {
void CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
CRef func_001D8B20(const CRef &value, const char *first, ...);
CRef func_001D8A38(const char *first, ...);
int IdCurrentLevel(void);
int LootId(LOOT *);
SAVEPATH *PpathCrfodbLoot(CRFODB *);
SAVEPATH *PpathFindBootyOid(int oid);
int CploFindSwObjectsByClass(SW *, int, int, int, int, CRFODB **);
SAVEPATH *func_00143AF0(JT *, int);
SAVEPATH *func_002109B8(int);
int memcmp(const void *, const void *, unsigned int);
int sprintf(char *, const char *, ...);
extern SW B_003DD490;
extern const char RO_002A4D50[], RO_002A4DB0[], RO_002A4DC0[], RO_002A4DC8[];
}
/* Keeps the save in step with the loot the player carries. Mode 0: the player swaps loot with a crate (the crate's slot takes the
   player's loot or the player's id, the booty's slot is cleared when the crate was empty). Mode 1: the loot is delivered (the booty's
   slot is cleared and the delivery count of that booty goes up). Mode 2: after a load, the held loot is tied again to the crate whose
   object id ends the booty's save path. Every save write is the SAVEDATA setter; func_001D8A38 and func_001D8B20 take a
   terminating 0. */
extern "C" void UpdateJtLootSave(JT *self, int mode, CRFODB *pcrfodb)
{
    char frame[0x10];
    CStackFrame_Construct(frame);
    switch (mode) {
    case 0: {
        CRef result = func_001D8B20(CRef(pcrfodb->ploot != 0 ? LootId(pcrfodb->ploot) : -1, TAGK_S32), self->Slot103(), RO_002A4DB0, 0);
        if (self->plootHeld != 0) {
            if (pcrfodb->ploot == 0) {
                SAVEPATH *ppathBooty = PpathFindBootyOid(self->oid);
                B_003D4A60.SetInt(ppathBooty, -1);
            }
            SAVEPATH *ppath = PpathCrfodbLoot(pcrfodb);
            B_003D4A60.SetInt(ppath, LootId(self->plootHeld));
        } else {
            B_003D4A60.SetInt(PpathCrfodbLoot(pcrfodb), self->oid);
        }
        break;
    }
    case 1: {
        SAVEPATH *ppathBooty = PpathFindBootyOid(self->oid);
        if (ppathBooty != 0) {
            B_003D4A60.SetInt(ppathBooty, -1);
        }
        CRef result = func_001D8B20(CRef(-1, TAGK_S32), self->Slot103(), RO_002A4DB0, 0);
        int idLoot = self->plootHeld->plootdefSel->field_0x4;
        if (idLoot != -1) {
            char buffer[0x20];
            sprintf(buffer, RO_002A4D50, idLoot);
            result = func_001D8A38(RO_002A4DC0, RO_002A4DC8, buffer, 0);
            result = func_001D8B20(CRef(result.m_tag.m_n + 1, TAGK_S32), RO_002A4DC0, RO_002A4DC8, buffer, 0);
        }
        break;
    }
    case 2: {
        SAVEPATH *ppath = func_00143AF0(self, LootId(self->plootHeld));
        int level = IdCurrentLevel();
        if (ppath != 0 && level != -1) {
            SAVEPATH *ppathLevel = func_002109B8(level);
            int fMatch = 0;
            if (ppathLevel->csym >= 4) {
                if (memcmp(ppath->asym, ppathLevel->asym, 8) == 0)
                    fMatch = 1;
            }
            if (fMatch != 0) {
                CRFODB *apcrfodb[8];
                int count = CploFindSwObjectsByClass(&B_003DD490, 5, 0x25, 0, 0xF, apcrfodb);
                for (int index = 0; index < count; index++) {
                    if (apcrfodb[index]->oid == ppath->asym[6]) {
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
