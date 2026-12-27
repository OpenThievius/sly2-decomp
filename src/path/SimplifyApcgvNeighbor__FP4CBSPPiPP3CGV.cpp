#include "sly2.h"
#include "alloc.h"
#include "stackframe.h"
#include "cg.h"
#include "bsp.h"
struct CBSP;
extern "C" {
void *AllocateBackMemory(ALLOCREQ *);
void CopyAb__FPvT0Ui(void *, void *, unsigned);
int FClipEdgeToCg(CBSP *, QW, QW, int);
}

static inline void *PvAllocStack(ALLOCREQ *preq, int cb)
{
    preq->cb = cb;
    preq->cbAlign = 0x10;
    return AllocateBackMemory(preq);
}

void SimplifyApcgvNeighbor(CBSP *pbsp, int *pcpcgv, CGV **apcgv)
{
    CSTACKFRAME frame;
    CStackFrame_Construct(&frame);
    int cpcgv = *pcpcgv;
    ALLOCREQ req;
    CGV **kept = (CGV **)PvAllocStack(&req, cpcgv * sizeof(CGV *));
    kept[0] = apcgv[0];
    int ckept = 1;
    CGV **last = apcgv;
    CGV **cur = apcgv + 1;
    CGV **next = apcgv + 2;
    CGV **end = apcgv + cpcgv;
    while (next < end) {
        if (FClipEdgeToCg(pbsp, (*last)->pos, (*next)->pos, 0)) {
            kept[ckept] = *cur;
            ckept++;
            last = cur;
            cur = next;
            next++;
        } else {
            cur = next;
            next++;
        }
    }
    kept[ckept] = apcgv[cpcgv - 1];
    ckept++;
    if (ckept < cpcgv) {
        if (ckept > 2) SimplifyApcgvNeighbor(pbsp, &ckept, kept);
    }
    CopyAb__FPvT0Ui(apcgv, kept, ckept * sizeof(CGV *));
    *pcpcgv = ckept;
    CStackFrame_Destructor(&frame, 2);
}
