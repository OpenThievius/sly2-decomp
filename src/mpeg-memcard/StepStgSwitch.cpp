// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "stgswitch.h"
struct SW;
extern "C" {
struct LO;
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
struct SO;
void ShowAloGlob(SO *pso, int oid);
struct SO;
void HideAloGlob(SO *pso, s32 oid);
struct SO;
void EnableAloPart(SO *pso, int alo);
struct SO;
void DisableAloPart(SO *pso, int alo);
extern SW g_sw;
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
                        plo = PloFindSwObject_thunk(&g_sw, 1, pent->arg, pstg);
                        if (plo == 0)
                            continue;
                    }
                    switch (pent->kind) {
                    case STGENTK_AddObject: plo->Add(); break;
                    case STGENTK_RemoveObject: plo->Remove(); break;
                    case STGENTK_ShowGlob: ShowAloGlob(pstg, pent->arg); break;
                    case STGENTK_HideGlob: HideAloGlob(pstg, pent->arg); break;
                    case STGENTK_EnablePart: EnableAloPart(pstg, pent->arg); break;
                    case STGENTK_DisablePart: DisableAloPart(pstg, pent->arg); break;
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
                        plo = PloFindSwObject_thunk(&g_sw, 1, pent->arg, pstg);
                        if (plo == 0)
                            continue;
                    }
                    switch (pent->kind) {
                    case STGENTK_AddObject: plo->Remove(); break;
                    case STGENTK_RemoveObject: plo->Add(); break;
                    case STGENTK_ShowGlob: HideAloGlob(pstg, pent->arg); break;
                    case STGENTK_HideGlob: ShowAloGlob(pstg, pent->arg); break;
                    case STGENTK_EnablePart: DisableAloPart(pstg, pent->arg); break;
                    case STGENTK_DisablePart: EnableAloPart(pstg, pent->arg); break;
                    }
                }
            } while (istageTarget < pstg->istage);
        }
        pstg->fPending = 0;
    }
}
}
