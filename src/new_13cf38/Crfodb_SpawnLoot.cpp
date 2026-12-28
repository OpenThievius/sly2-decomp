// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "loot.h"
#include "crfodb.h"
#include "sw.h"
extern "C" SW B_003DD490;
int IdlootCrfodb(CRFODB *);
extern "C" LOOT *PloLeaseCloneObject(void *, int);
extern "C" void SelectLootDef(LOOT *, int);
extern "C" void SetLootState(LOOT *, int);
/* A callback the world runs; the argument is never read. */
extern "C" void Crfodb_SpawnLoot(CRFODB *pcrfodb, int nUnused)
{
    SW *psw;
    if (pcrfodb->ploot == 0) {
        psw = &B_003DD490;
        if (psw->ppool != 0) {
            int idLoot = IdlootCrfodb(pcrfodb);
            if (idLoot != -1) {
                LOOT *ploot = PloLeaseCloneObject(psw->ppool, 0);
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
