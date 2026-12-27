#include "sly2.h"
#include "alloc.h"
#include "stackframe.h"
#include "job.h"
extern "C" void *AllocateZeroedBackMemory(ALLOCREQ *);
extern "C" int CploFindSwObjectsByClass(void *, int, int, int, int, void *);
#include "sw.h"
extern "C" SW B_003DD490;
static inline int Clamp(int v, int lo, int hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
extern "C" int NPercentComplete(void *pgame)
{
    char frame[16];
    int ctaskCounted = 0;
    int ctaskComplete = 0;
    CStackFrame_Construct(frame);
    ALLOCREQ req;
    ALLOCREQ *preq = &req;
    preq->cb = B_003DD490.ctask * sizeof(TASK *);
    preq->cbAlign = 0x10;
    TASK **aptask = (TASK **)AllocateZeroedBackMemory(preq);
    int cptask = CploFindSwObjectsByClass(&B_003DD490, 5, CID_TASK, 0, B_003DD490.ctask, aptask);
    for (int i = 0; i < cptask; i++) {
        TASK *ptask = aptask[i];
        if (ptask->cdep != 0) {
            ctaskCounted++;
            if (ptask->state == 3)
                ctaskComplete++;
        }
    }
    if (ctaskComplete == 0) {
        CStackFrame_Destructor(frame, 2);
        return 0;
    }
    if (ctaskComplete == ctaskCounted) {
        CStackFrame_Destructor(frame, 2);
        return 100;
    }
    int result = Clamp(ctaskComplete * 100 / ctaskCounted, 1, 99);
    CStackFrame_Destructor(frame, 2);
    return result;
}
