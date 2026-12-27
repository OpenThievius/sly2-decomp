// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "alloc.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "stackframe.h"
#include "cg.h"

struct CGV;
struct ASTARNODE { CGV *pcgv; float sPriority; float sCost; ASTARNODE *pparent; int cStep; ASTARNODE *pnext; };

extern "C" s32 IcgvFromPcgv__FP2CGP3CGV(struct CG *pcg, struct CGV *pcgv);
extern "C" void *AllocateZeroedBackMemory(ALLOCREQ *);
extern "C" void *AllocateBackMemory(ALLOCREQ *);

static inline void *PvAllocStackClear(ALLOCREQ *preq, int cb)
{
    preq->cb = cb;
    preq->cbAlign = 0x10;
    return AllocateZeroedBackMemory(preq);
}
static inline void *PvAllocStack(ALLOCREQ *preq, int cb)
{
    preq->cb = cb;
    preq->cbAlign = 0x10;
    return AllocateBackMemory(preq);
}

/* whether the search has reached pcgvNext before; marks it. The goal is never marked */
static inline int FVisited(CG *pcg, CGV *pcgvNext, CGV *pcgvGoal, int *avisited)
{
    if (pcgvNext == pcgvGoal)
        return 0;
    int *pvisited = (int *)(IcgvFromPcgv__FP2CGP3CGV(pcg, pcgvNext) * sizeof(int) + (sptr)avisited);
    if (*pvisited != 0)
        return 1;
    *pvisited = 1;
    return 0;
}

extern "C" void FindPathAStar__FP2CGP3CGVT1iPiPP3CGV(CG *pcg, CGV *pcgvStart, CGV *pcgvGoal, int unused, int *pccgvPath, CGV **apcgvPath)
{
    ASTARNODE nodeStart;
    CSTACKFRAME frame;
    ALLOCREQ req;
    ASTARNODE *pnodeOpen;
    CStackFrame_Construct(&frame);
    int *avisited = (int *)PvAllocStackClear(&req, pcg->ccgv * sizeof(int));
    *apcgvPath = pcgvStart;
    pnodeOpen = 0;
    ASTARNODE *pnode = &nodeStart;
    nodeStart.cStep = 1;
    nodeStart.pcgv = pcgvStart;
    nodeStart.sCost = 0;
    nodeStart.pparent = 0;
    nodeStart.sPriority = LaneX(SqrtX(SquaredLengthXy(VectorSub(pcgvStart->pos, pcgvGoal->pos))));
    if (pcgvStart != pcgvGoal) {
        do {
            CGV *pcgv = pnode->pcgv;
            for (int iedge = 0; iedge < pcgv->cedge; iedge++) {
                CGVEDGE *pedge = &pcgv->aedge[iedge];
                CGV *pcgvNext = pedge->pcgvTo;
                if (!FVisited(pcg, pcgvNext, pcgvGoal, avisited)) {
                    ASTARNODE *pnodeNew = (ASTARNODE *)PvAllocStack(&req, sizeof(ASTARNODE));
                    pnodeNew->pcgv = pcgvNext;
                    float sCost = pnode->sCost + pedge->dist;
                    pnodeNew->sCost = sCost;
                    float sPriority = sCost + LaneX(SqrtX(SquaredLengthXy(VectorSub(pcgv->pos, pcgvGoal->pos))));
                    pnodeNew->sPriority = sPriority;
                    pnodeNew->pparent = pnode;
                    pnodeNew->cStep = pnode->cStep + 1;
                    ASTARNODE **ppnodeLink = &pnodeOpen;
                    ASTARNODE *pnodeScan;
                    for (pnodeScan = pnodeOpen; pnodeScan != 0; pnodeScan = pnodeScan->pnext) {
                        if (pnodeNew->sPriority < pnodeScan->sPriority)
                            break;
                        ppnodeLink = &pnodeScan->pnext;
                    }
                    pnodeNew->pnext = pnodeScan;
                    *ppnodeLink = pnodeNew;
                }
            }
            pnode = pnodeOpen;
            if (pnode == 0)
                break;
            pnodeOpen = pnode->pnext;
        } while (pnode->pcgv != pcgvGoal);
    }
    if (pnode != 0) {
        *pccgvPath = pnode->cStep;
        do {
            apcgvPath[pnode->cStep - 1] = pnode->pcgv;
            pnode = pnode->pparent;
        } while (pnode != 0);
    } else {
        *pccgvPath = 0;
    }
    CStackFrame_Destructor(&frame, 2);
}
