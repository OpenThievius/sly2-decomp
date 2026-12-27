// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicenodes.h"
struct SLOTHEAP;
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
void VarbPtr_Destructor(VARB **, int);
struct CRef;
void CRef_Destruct(CRef *pref);
void UnlinkVarbNode(VARB *);
extern char B_004520D0[];
}
void VarbPtr_Assign(VARB **ppvarb, VARB *pvarb)
{
    if (pvarb != 0)
        pvarb->node.cref++;
    VARB *pvarbOld = *ppvarb;
    if (pvarbOld != 0) {
        if (--pvarbOld->node.cref == 0) {
            VarbPtr_Destructor(&pvarbOld->pvarbNext, 2);
            CRef_Destruct(&pvarbOld->ref);
            UnlinkVarbNode(pvarbOld);
            FreeSlotheapPv((SLOTHEAP *)B_004520D0, pvarbOld);
        }
    }
    *ppvarb = pvarb;
}
