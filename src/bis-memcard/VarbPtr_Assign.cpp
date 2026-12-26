// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicenodes.h"
extern "C" {
void VarbPtr_Destructor(VARB **, int);
void CRef_Destruct(void *);
void UnlinkVarbNode(VARB *);
void FreeSlotheapPv(void *, void *);
extern char B_004520D0[];
}
void VarbPtr_Assign(VARB **self, VARB *pair)
{
    if (pair != 0)
        pair->node.cref++;
    VARB *old = *self;
    if (old != 0) {
        if (--old->node.cref == 0) {
            VarbPtr_Destructor(&old->pvarbNext, 2);
            CRef_Destruct(&old->ref);
            UnlinkVarbNode(old);
            FreeSlotheapPv(B_004520D0, old);
        }
    }
    *self = pair;
}
