#include "sly2.h"
#include "alloc.h"
#include "job.h"
#include "sw.h"
extern "C" int CStackFrame_Construct(void *);
extern "C" void CStackFrame_Destructor(void *, int);
extern "C" void *PvAllocStackClearImpl__Fi(ALLOCREQ *);
extern "C" int CploFindSwObjectsByClass(void *, int, int, int, int, void *);
extern "C" void VisitTaskInOrder(TASK *, int *, TASK **, int, int);
extern "C" SW B_003DD490;
extern "C" void OrderTasks(int *pctask, TASK ***paptask)
{
    *pctask = 0;
    ALLOCREQ req;
    int align = 0x10;
    req.cb = B_003DD490.ctask << 2;
    *paptask = (TASK **)PvAllocStackClearImpl__Fi((req.cbAlign = align, &req));
    char frame[16];
    CStackFrame_Construct(frame);
    int bytes = B_003DD490.ctask << 2;
    req.cbAlign = align;
    req.cb = bytes;
    TASK **all = (TASK **)PvAllocStackClearImpl__Fi(&req);
    int found = CploFindSwObjectsByClass(&B_003DD490, 5, 0x85, 0, B_003DD490.ctask, all);
    for (int i = 0; i < found; i++)
        all[i]->cVisit = 0;
    for (int i = 0; i < found; i++) {
        TASK *task = all[i];
        if (task->cprereq == 0)
            VisitTaskInOrder(task, pctask, *paptask, 0, 0);
    }
    CStackFrame_Destructor(frame, 2);
}
