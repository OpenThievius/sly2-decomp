// SPDX-License-Identifier: GPL-3.0-or-later
#include "timedcall.h"
extern "C" {
void CPairPtr_Destructor(CPair **, int);
void CRef_Destruct(void *);
void UnlinkPairNode(CPair *);
void FreeSlotheapPv(void *, void *);
void __builtin_delete(void *);
extern char B_004520A8[];
}
void CPairPtr_Destructor(CPair **self, int flags)
{
    CPair *pair = *self;
    if (pair != 0) {
        if (--pair->cref == 0) {
            CPairPtr_Destructor(&pair->next, 2);
            CRef_Destruct(&pair->ref);
            UnlinkPairNode(pair);
            FreeSlotheapPv(B_004520A8, pair);
        }
    }
    if (flags & 1)
        __builtin_delete(self);
}
