// SPDX-License-Identifier: GPL-3.0-or-later
#include "sidebag.h"
struct SLOTHEAP;
extern "C" {
void VarbPtr_Destructor(VARB **, int);
void UnlinkVarbNode(VARB *);
void UnlinkSidebagNode(SIDEBAG *);
void FreeSlotheapPv(SLOTHEAP *, void *);
extern SLOTHEAP B_004520D0;
extern SLOTHEAP B_00452148;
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
                    FreeSlotheapPv(&B_004520D0, pvarb);
                }
            }
            UnlinkSidebagNode(psidebagOld);
            FreeSlotheapPv(&B_00452148, psidebagOld);
        }
    }
    *ppsidebag = psidebag;
}
