// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "stgswitch.h"
#include "stackframe.h"
extern "C" void *AllocateBackMemory(ALLOCREQ *);
extern "C" void *AllocateZeroedBackMemory(ALLOCREQ *);
extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
extern "C" void CSo_LoadFromBrx(SO *pso, BufferedStream *pbis);
static inline ALLOCREQ *Aligned(ALLOCREQ *preq)
{
    preq->cbAlign = 0x10;
    return preq;
}
/* Loads into scratch arrays of the largest size, then copies what was used into the world's memory. anode[-1] is a stage
   of its own, so the array is allocated and copied from one node before anode. */
extern "C" void LoadStgSwitchFromBrx(STGSWITCH *pstgsw, BufferedStream *pbis)
{
    CSTACKFRAME frame;
    CStackFrame_Construct(&frame);
    ALLOCREQ req;
    req.cb = CSTGCLASS_MAX * sizeof(STGCLASS);
    pstgsw->aclass = (STGCLASS *)AllocateBackMemory(Aligned(&req));
    req.cb = CSTGNODE_MAX * sizeof(STGNODE);
    pstgsw->anode = (STGNODE *)AllocateZeroedBackMemory(Aligned(&req)) + 1;
    CSo_LoadFromBrx((SO *)pstgsw, pbis);
    STGCLASS *aclass = pstgsw->aclass;
    pstgsw->istage = 0;
    req.cb = pstgsw->cclass * sizeof(STGCLASS);
    pstgsw->aclass = (STGCLASS *)PvAllocSwCopyImpl__FiPv(Aligned(&req), aclass);
    if (pstgsw->cstage != 0) {
        req.cbAlign = 0x10;
        req.cb = pstgsw->cstage * sizeof(STGNODE) + sizeof(STGNODE);
        pstgsw->anode = (STGNODE *)PvAllocSwCopyImpl__FiPv(&req, pstgsw->anode - 1) + 1;
        for (int istage = -1; istage < pstgsw->cstage; istage++) {
            STGNODE *pnode = pstgsw->anode + istage;
            STGENT *aent = pnode->aent;
            req.cb = pnode->count * sizeof(STGENT);
            pnode->aent = (STGENT *)PvAllocSwCopyImpl__FiPv(Aligned(&req), aent);
            for (int ient = 0; ient < pnode->count; ient++) {
                STGENT *pent = pnode->aent + ient;
                if (pent->kind == STGENTK_TaskStates) {
                    void *pv = pent->pv;
                    req.cb = 8;
                    pent->pv = PvAllocSwCopyImpl__FiPv(Aligned(&req), pv);
                }
            }
        }
    } else {
        pstgsw->anode = 0;
    }
    CStackFrame_Destructor(&frame, 2);
}
