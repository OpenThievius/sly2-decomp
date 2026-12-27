// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "stgswitch.h"
struct SW;
extern "C" {
struct LO;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
struct SO;
void func_001F6978(SO *pso, int oid);
struct SO;
void func_001F69F8(SO *pso, s32 oid);
struct SO;
void func_001F6AC8(SO *pso, int alo);
struct SO;
void func_001F6B48(SO *pso, int alo);
extern SW B_003DD490;
void StepStgSwitch(STGSWITCH *pstg, int oidStage)
{
    int istageTarget = pstg->istage;
    if (oidStage == OID_STGSWITCH_RESET) {
        istageTarget = 0;
    } else if (oidStage == OID_STGSWITCH_FINISH) {
        istageTarget = pstg->cstage;
    } else if (oidStage != -1) {
        for (int istage = 0; istage < pstg->cstage; istage++) {
            if (pstg->anode[istage].id == oidStage) {
                istageTarget = istage;
                break;
            }
        }
    }
    int istage = pstg->istage;
    if (istage != istageTarget) {
        if (istage < istageTarget) {
            do {
                pstg->istage = istage + 1;
                STGNODE *pnode = &pstg->anode[istage];
                for (int ient = 0; ient < pnode->count; ient++) {
                    STGENT *pent = &pnode->aent[ient];
                    LO *plo = 0;
                    if ((GRFSTGENTK_OBJECT >> pent->kind) & 1) {
                        plo = PloFindSwObject_thunk(&B_003DD490, 1, pent->arg, pstg);
                        if (plo == 0)
                            continue;
                    }
                    switch (pent->kind) {
                    case STGENTK_AddObject: plo->Add(); break;
                    case STGENTK_RemoveObject: plo->Remove(); break;
                    case STGENTK_ShowGlob: func_001F6978(pstg, pent->arg); break;
                    case STGENTK_HideGlob: func_001F69F8(pstg, pent->arg); break;
                    case STGENTK_EnablePart: func_001F6AC8(pstg, pent->arg); break;
                    case STGENTK_DisablePart: func_001F6B48(pstg, pent->arg); break;
                    }
                }
                istage = pstg->istage;
            } while (istage < istageTarget);
        } else if (istageTarget < istage) {
            do {
                pstg->istage -= 1;
                STGNODE *pnode = &pstg->anode[pstg->istage];
                int ient = pnode->count;
                while (ient-- > 0) {
                    STGENT *pent = &pnode->aent[ient];
                    LO *plo = 0;
                    if ((GRFSTGENTK_OBJECT >> pent->kind) & 1) {
                        plo = PloFindSwObject_thunk(&B_003DD490, 1, pent->arg, pstg);
                        if (plo == 0)
                            continue;
                    }
                    switch (pent->kind) {
                    case STGENTK_AddObject: plo->Remove(); break;
                    case STGENTK_RemoveObject: plo->Add(); break;
                    case STGENTK_ShowGlob: func_001F69F8(pstg, pent->arg); break;
                    case STGENTK_HideGlob: func_001F6978(pstg, pent->arg); break;
                    case STGENTK_EnablePart: func_001F6B48(pstg, pent->arg); break;
                    case STGENTK_DisablePart: func_001F6AC8(pstg, pent->arg); break;
                    }
                }
            } while (istageTarget < pstg->istage);
        }
        pstg->fPending = 0;
    }
}
}
