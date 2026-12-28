#include "sly2.h"
#include "alloc.h"
#include "job.h"
#include "sw.h"
#include "stackframe.h"
extern "C" void *AllocateZeroedBackMemory(ALLOCREQ *);
extern "C" int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
extern "C" void VisitTaskInOrder(TASK *, int *, TASK **, int, int);
extern "C" SW g_sw;
static inline ALLOCREQ *Aligned(ALLOCREQ *request)
{
    request->cbAlign = 0x10;
    return request;
}
extern "C" void OrderTasks(int *pctask, TASK ***paptask)
{
    *pctask = 0;
    ALLOCREQ req;
    req.cb = g_sw.ctask * sizeof(TASK *);
    *paptask = (TASK **)AllocateZeroedBackMemory(Aligned(&req));
    CSTACKFRAME frame;
    CStackFrame_Construct(&frame);
    req.cb = g_sw.ctask * sizeof(TASK *);
    TASK **all = (TASK **)AllocateZeroedBackMemory(Aligned(&req));
    int found = CploFindSwObjectsByClass(&g_sw, 5, CID_TASK, 0, g_sw.ctask, (LO **)all);
    for (int i = 0; i < found; i++)
        all[i]->cVisit = 0;
    for (int i = 0; i < found; i++) {
        TASK *task = all[i];
        if (task->cprereq == 0)
            VisitTaskInOrder(task, pctask, *paptask, 0, 0);
    }
    CStackFrame_Destructor(&frame, 2);
}
