// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sidebag.h"
extern "C" {
void VarbPtr_Destructor(VARB **, int);
struct CRef;
void CRef_Destruct(CRef *pref);
void UnlinkVarbNode(VARB *);
void FreeSlotheapPv(void *, void *);
void __builtin_delete(void *);
extern char B_004520D0[];
}
void VarbPtr_Destructor(VARB **ppvarb, int grf)
{
    VARB *varb = *ppvarb;
    if (varb != 0) {
        if (--varb->node.cref == 0) {
            VarbPtr_Destructor(&varb->pvarbNext, 2);
            CRef_Destruct(&varb->ref);
            UnlinkVarbNode(varb);
            FreeSlotheapPv(B_004520D0, varb);
        }
    }
    if (grf & 1)
        __builtin_delete(ppvarb);
}
