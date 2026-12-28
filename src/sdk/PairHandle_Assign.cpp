// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "timedcall.h"
extern "C" {
void CPairPtr_Destructor(CPair **, int);
struct CRef;
void CRef_Destruct(CRef *pref);
void UnlinkPairNode(CPair *);
}
extern "C" void PairHandle_Assign(CPair **ppair, CPair *pair)
{
    if (pair != 0)
        pair->cref++;
    CPair *old = *ppair;
    if (old != 0) {
        if (--old->cref == 0) {
            CPairPtr_Destructor(&old->next, 2);
            CRef_Destruct(&old->ref);
            UnlinkPairNode(old);
            FreeSlotheapPv(&g_slotheapPair, old);
        }
    }
    *ppair = pair;
}
