// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "splicenodes.h"
struct SLOTHEAP;
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
void CPairPtr_Destructor(CPair **, int);
struct CRef;
void CRef_Destruct(CRef *pref);
void UnlinkPairNode(CPair *);
void UnlinkProcNode(CProc *);
void CFrame_DeletingDestructor(CFrame *pframe, unsigned grf);
}
/* drops a counted pointer to a pair, freeing the pair with its last reference */
static inline void ReleasePair(CPair *ppair)
{
    if (ppair != 0) {
        if (--ppair->cref == 0) {
            CPairPtr_Destructor(&ppair->next, 2);
            CRef_Destruct(&ppair->ref);
            UnlinkPairNode(ppair);
            FreeSlotheapPv(&B_004520A8, ppair);
        }
    }
}

extern "C" void CProc_DeletingDestructor(CProc *pproc, int grf)
{
    ReleasePair(pproc->ppairCode);
    ReleasePair(pproc->ppairFormals);
    CFrame *pframe = pproc->pframe;
    if (pframe != 0) {
        if (--pframe->node.cref == 0) CFrame_DeletingDestructor(pframe, 3);
    }
    UnlinkProcNode(pproc);
    if (grf & 1) FreeSlotheapPv(&B_00452120, pproc);
}
