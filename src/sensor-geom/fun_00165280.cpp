#include "sly2.h"
#include "job.h"
#include "stackframe.h"
#include "sw.h"
#include "cref.h"
#include "jobmgr.h"
#include "causescope.h"
extern "C" {
extern SW B_003DD490;
extern const char RO_002A5238[]; // "oidPoCurrent"
extern "C" void OrderTasks(int *, TASK ***);
TASK *PloFindSwObject_thunk(SW *, int, int, void *);
void SetTaskState(TASK *, int);
extern "C" CRef func_001D8B20(const CRef &value, const char *first, ...);
}
extern "C" void func_00165280(JOBMGR *self)
{
    if (!(B_003DD490.loadreq.grf & 8))
        return;
    CSTACKFRAME frame;
    int ctask;
    TASK **aptask;
    CStackFrame_Construct(&frame);
    OrderTasks(&ctask, &aptask);
    for (int index = 0; index < ctask; index++) {
        TASK *ptask = aptask[index];
        CAUSESCOPE hold(ptask, 3, 0);
        RestoreTaskStateFromSave(ptask);
    }
    TASK *ptaskRestart = PloFindSwObject_thunk(&B_003DD490, 0x105, self->oidRestart, 0);
    self->oidJob = ptaskRestart->job->oid;
    self->oidTask = ptaskRestart->oid;
    {
    CAUSESCOPE holdRestart(ptaskRestart, 3, 0);
    SetTaskState(ptaskRestart, 1);
    int oidPo = ptaskRestart->field_0xC0;
    if (oidPo != -1) {
        func_001D8B20(CRef(oidPo, TAGK_S32), RO_002A5238, 0);
    }
    for (int index = 0; index < ctask; index++) {
        TASK *ptask = aptask[index];
        CAUSESCOPE hold(ptask, 3, 0);
        ApplyTaskState(ptask, -1);
    }
    B_003DD490.loadreq.field_0x44 = ptaskRestart->oidSpawn;
    B_003DD490.loadreq.field_0x48 = -1;
    B_003DD490.loadreq.grf = (B_003DD490.loadreq.grf & ~8) | 4;
    }
    CStackFrame_Destructor(&frame, 2);
}
