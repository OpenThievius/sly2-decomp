// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "sidebag.h"
extern "C" {
void UnlinkVarbNode(VARB *);
void UnlinkSidebagNode(SIDEBAG *);
}
extern "C" void SidebagPtr_Assign(SIDEBAG **ppsidebag, SIDEBAG *psidebag)
{
    if (psidebag != 0)
        psidebag->node.cref++;
    SIDEBAG *psidebagOld = *ppsidebag;
    if (psidebagOld != 0) {
        if (--psidebagOld->node.cref == 0) {
            VARB *pvarb = psidebagOld->pvarb;
            if (pvarb != 0) {
                if (--pvarb->node.cref == 0) {
                    VarbPtr_Destructor(&pvarb->pvarbNext, 2);
                    pvarb->ref.Decref();
                    UnlinkVarbNode(pvarb);
                    FreeSlotheapPv(&g_slotheapVarb, pvarb);
                }
            }
            UnlinkSidebagNode(psidebagOld);
            FreeSlotheapPv(&g_slotheapSidebag, psidebagOld);
        }
    }
    *ppsidebag = psidebag;
}
