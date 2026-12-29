// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "sw.h"
#include "stgswitch.h"
#include "oxa.h"

struct XP;

extern SW g_sw;
extern "C" {
void QueueSoContactCallback(SO *);
int FStgSwitchDone(STGSWITCH *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct LO;
void SetStgSwitchHitter(STGSWITCH *pstgswitch, LO *plo, int kind);
void FreeSwMqList__FP2SWP2MQ(SW *, XP *);
}

extern "C" void HandleStgSwitchContacts(STGSWITCH *pstg)
{
    QueueSoContactCallback(pstg);
    if (FStgSwitchDone(pstg))
        return;
    for (OX *pox = pstg->poxa->first; pox != 0; pox = pox->next) {
        if (pox->pair->pxp == 0)
            continue;
        for (int icls = 0; icls < pstg->cclass; icls++) {
            STGCLASS *pclass = &pstg->aclass[icls];
            if (pclass->field_0x4 != 0 && FIsBasicDerivedFrom(pox->pso, pclass->cid)) {
                if (!(pstg->grfso & 0x03000000))
                    SetStgSwitchHitter(pstg, pox->pso, 0);
                if (FIsBasicDerivedFrom(pox->pso, CID_STGSWITCH)) {
                    STGSWITCH *pstgOther = (STGSWITCH *)pox->pso;
                    int iclsOther = 0;
                    while (iclsOther < pstgOther->cclass) {
                        STGCLASS *pclassOther = &pstgOther->aclass[iclsOther];
                        if (pclassOther->field_0x4 != 0 && FIsBasicDerivedFrom(pstg, pclassOther->cid)) {
                            SetStgSwitchHitter(pstgOther, pstg, 0);
                            break;
                        }
                        iclsOther++;
                    }
                }
                pstg->Slot54(pox->pso);
                pox->pso->Slot54(pstg);
                FreeSwMqList__FP2SWP2MQ(&g_sw, pox->pxp);
                pox->pair->pxp = 0;
                pox->pxp = 0;
                break;
            }
        }
    }
}
