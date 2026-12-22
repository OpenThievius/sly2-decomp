// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "alloc.h"
#include "ps2inline.h"
#include "vu.h"
#include "vu0inline.h"

/* the path graph (include/cg.h) as this function reads it: a vertex with its edges, and a triangle of three vertices */
struct CGV;
struct CGVEDGE { CGV *pcgvTo; f32 dist; };
struct CGV { QW pos; s32 cedge; CGVEDGE *aedge; };
struct CGT { CGV *apcgv[3]; };
struct CGE;
struct CG { s32 ccgv; CGV *acgv; s32 ccgf; void *acgf; s32 ccge; CGE *acge; };
struct CBSP;

extern "C" {
CGT *PcgtPointInCgSafe(CG *, CGE *, QW, int);
QW PosClosestOnCgt(CGT *, QW);
void *CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
extern float D_002C0C04;
extern QW g_2a2da0;
}
void FindPathAStar(CG *, CGV *, CGV *, int, int *, CGV **);
void SimplifyApcgvNeighbor(CBSP *, int *, CGV **);

static inline void *PvAllocStack(ALLOCREQ *preq, int cb)
{
    preq->cb = cb;
    preq->cbAlign = 0x10;
    return PvAllocStackImpl__Fi(preq);
}

static inline int Min(int first, int second) { return first < second ? first : second; }

/* the distance between two points in the xy plane */
static inline QW DistanceXy(const QW &first, const QW &second)
{
    return SqrtX(SquaredLengthXy(VectorSubByReference(first, second)));
}

static inline int FFartherXy(float distance, const QW &first, const QW &second)
{
    return distance < LaneXMoved(DistanceXy(first, second));
}

/* Finds a path through the graph from posFrom to posTo: the points go to apos (at most cposMax from the graph), neighbours closer than
   D_002C0C04 merged; returns their count, 0 when either end is outside the graph. */
extern "C" int CposFindPath__FP2CGP6VECTORT1iT1(CG *pcg, QW posFrom, QW posTo, int cposMax, VU_VECTOR *apos)
{
    char frame[16];
    int cpos;
    VU_VECTOR *pposFirst;
    CGT *pcgtFrom = PcgtPointInCgSafe(pcg, pcg->acge, posFrom, 1);
    if (pcgtFrom == 0)
        return 0;
    QW posStart = PosClosestOnCgt(pcgtFrom, posFrom);
    CGT *pcgtTo = PcgtPointInCgSafe(pcg, pcg->acge, posTo, 1);
    if (pcgtTo == 0)
        return 0;
    QW posEnd = PosClosestOnCgt(pcgtTo, posTo);
    if (pcgtFrom == pcgtTo) {
        apos[0].m_q = posFrom;
        apos[1].m_q = posStart;
        apos[2].m_q = posEnd;
        cpos = 3;
        pposFirst = &apos[1];
    } else {
        ALLOCREQ req;
        CGV cgvStart;
        CGV cgvEnd;
        int ccgv;
        CStackFrame_Construct(frame);
        pposFirst = &apos[1];
        CGV **apcgv = (CGV **)PvAllocStack(&req, 0x200);
        cgvStart.pos = posStart;
        cgvStart.cedge = 3;
        cgvStart.aedge = (CGVEDGE *)PvAllocStack(&req, 3 * sizeof(CGVEDGE));
        for (int icgv = 0; icgv < 3; icgv++) {
            CGV *pcgv = pcgtFrom->apcgv[icgv];
            CGVEDGE *pedge = &cgvStart.aedge[icgv];
            pedge->pcgvTo = pcgv;
            StoreLaneXWord(&pedge->dist, DistanceXy(posStart, pcgv->pos));
        }
        CGV *pcgvEnd = &cgvEnd;
        cgvEnd.pos = posEnd;
        cgvEnd.cedge = 0;
        cgvEnd.aedge = 0;
        for (int icgv = 0; icgv < 3; icgv++) {
            CGV *pcgv = pcgtTo->apcgv[icgv];
            CGVEDGE *pedge = &pcgv->aedge[pcgv->cedge++];
            pedge->pcgvTo = pcgvEnd;
            StoreLaneXWord(&pedge->dist, DistanceXy(pcgv->pos, posEnd));
        }
        FindPathAStar(pcg, &cgvStart, pcgvEnd, 0x80, &ccgv, apcgv);
        if (ccgv >= 3)
            SimplifyApcgvNeighbor((CBSP *)pcg, &ccgv, apcgv);
        cpos = Min(cposMax, ccgv);
        for (int ipos = 0; ipos < cpos; ipos++)
            apos[ipos].m_q = apcgv[ipos]->pos;
        for (int icgv = 0; icgv < 3; icgv++)
            pcgtTo->apcgv[icgv]->cedge--;
        CStackFrame_Destructor(frame, 2);
    }
    VU_VECTOR *pposEnd = &apos[cpos];
    QW posPrevious = apos[0].m_q;
    VU_VECTOR *pposOut = pposFirst;
    VU_VECTOR *ppos = pposOut;
    while (ppos < pposEnd) {
        if (FFartherXy(D_002C0C04, ppos->m_q, posPrevious)) {
            VU_VECTOR *pposFrom = ppos++;
            VU_VECTOR *pposTo = pposOut++;
            posPrevious = pposFrom->m_q;
            pposTo->m_q = posPrevious;
        } else {
            ppos++;
        }
    }
    cpos = pposOut - apos;
    if (cpos == 1) {
        apos[1].m_q = apos[0].m_q;
        cpos = 2;
        VectorHolder distance = VectorHolderFromValue(D_002C0C04); // retail: lw $v1,%lo(D_002C0C04)($v1); qmtc2.ni $v1,$vf3
        apos[0].m_q = ScaleAddX(apos[0].m_q, g_2a2da0, distance.m_q);
    }
    return cpos;
}
