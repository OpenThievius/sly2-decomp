#include "sly2.h"
#include "alloc.h"
struct TASK { u8 unknown_0x0[0x54]; int state; u8 unknown_0x58[0x48]; int dependents; };
extern "C" void CStackFrame_Construct(void *);
extern "C" void CStackFrame_Destructor(void *, int);
extern "C" void *PvAllocStackClearImpl__Fi(ALLOCREQ *);
extern "C" int CploFindSwObjectsByClass(void *, int, int, int, int, void *);
#include "sw.h"
extern "C" SW B_003DD490;
static inline int Clamp(int v, int lo, int hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
extern "C" int NPercentComplete(void)
{
    char frame[16];
    int total = 0;
    int closed = 0;
    CStackFrame_Construct(frame);
    ALLOCREQ req;
    ALLOCREQ *preq = &req;
    int align = 0x10;
    preq->cb = B_003DD490.ctask << 2;
    preq->cbAlign = align;
    TASK **tasks = (TASK **)PvAllocStackClearImpl__Fi(preq);
    int found = CploFindSwObjectsByClass(&B_003DD490, 5, 0x85, 0, B_003DD490.ctask, tasks);
    for (int i = 0; i < found; i++) {
        TASK *task = tasks[i];
        if (task->dependents != 0) {
            total++;
            if (task->state == 3)
                closed++;
        }
    }
    if (closed == 0) {
        CStackFrame_Destructor(frame, 2);
        return 0;
    }
    if (closed == total) {
        CStackFrame_Destructor(frame, 2);
        return 100;
    }
    int raw = closed * 100 / total;
    int result = Clamp(raw, 1, 99);
    CStackFrame_Destructor(frame, 2);
    return result;
}
