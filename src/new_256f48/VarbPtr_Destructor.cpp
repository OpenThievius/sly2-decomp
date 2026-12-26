// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "sidebag.h"
extern "C" {
void VarbPtr_Destructor(VARB **, int);
void CRef_Destruct(void *);
void UnlinkVarbNode(VARB *);
void FreeSlotheapPv(void *, void *);
void __builtin_delete(void *);
extern char B_004520D0[];
}
void VarbPtr_Destructor(VARB **self, int flags)
{
    VARB *varb = *self;
    if (varb != 0) {
        if (--varb->node.cref == 0) {
            VarbPtr_Destructor(&varb->pvarbNext, 2);
            CRef_Destruct(&varb->ref);
            UnlinkVarbNode(varb);
            FreeSlotheapPv(B_004520D0, varb);
        }
    }
    if (flags & 1)
        __builtin_delete(self);
}
