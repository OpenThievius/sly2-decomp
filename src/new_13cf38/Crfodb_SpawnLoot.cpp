// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "loot.h"
#include "crfodb.h"
#include "sw.h"
extern "C" SW g_sw;
int IdlootCrfodb(CRFODB *);
struct CLONEPOOL;
extern "C" LO *PloLeaseCloneObject(CLONEPOOL *ppool, int fTakeInWorld);
extern "C" void SelectLootDef(LOOT *, int);
extern "C" void SetLootState(LOOT *, int);
/* A callback the world runs; the argument is never read. */
extern "C" void Crfodb_SpawnLoot(CRFODB *pcrfodb, int nUnused)
{
    SW *psw;
    if (pcrfodb->ploot == 0) {
        psw = &g_sw;
        if (psw->ppool != 0) {
            int idLoot = IdlootCrfodb(pcrfodb);
            if (idLoot != -1) {
                LOOT *ploot = (LOOT *)PloLeaseCloneObject((CLONEPOOL *)psw->ppool, 0);
                pcrfodb->ploot = ploot;
                if (ploot != 0) {
                    SelectLootDef(ploot, idLoot);
                    pcrfodb->ploot->pguard = pcrfodb;
                    SetLootState(pcrfodb->ploot, LOOTS_CARRIED);
                }
            }
        }
    }
}
