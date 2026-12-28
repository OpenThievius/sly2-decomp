#include "sly2.h"
#include "job.h"
#include "stackframe.h"
#include "sw.h"
#include "cref.h"
#include "jobmgr.h"
#include "causescope.h"
extern "C" {
extern SW g_sw;
extern const char RO_002A5238[]; // "oidPoCurrent"
extern "C" void OrderTasks(int *, TASK ***);
LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
void SetTaskState(TASK *, int);
extern "C" CRef SetSaveValueByName(const CRef &value, const char *first, ...);
}
extern "C" void ApplySavedTaskStates(JOBMGR *self)
{
    if (!(g_sw.loadreq.grf & 8))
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
    TASK *ptaskRestart = (TASK *)PloFindSwObject_thunk(&g_sw, 0x105, self->oidRestart, 0);
    self->oidJob = ptaskRestart->job->oid;
    self->oidTask = ptaskRestart->oid;
    {
    CAUSESCOPE holdRestart(ptaskRestart, 3, 0);
    SetTaskState(ptaskRestart, 1);
    int oidPo = ptaskRestart->field_0xC0;
    if (oidPo != -1) {
        SetSaveValueByName(CRef(oidPo, TAGK_S32), RO_002A5238, 0);
    }
    for (int index = 0; index < ctask; index++) {
        TASK *ptask = aptask[index];
        CAUSESCOPE hold(ptask, 3, 0);
        ApplyTaskState(ptask, -1);
    }
    g_sw.loadreq.field_0x44 = ptaskRestart->oidSpawn;
    g_sw.loadreq.field_0x48 = -1;
    g_sw.loadreq.grf = (g_sw.loadreq.grf & ~8) | 4;
    }
    CStackFrame_Destructor(&frame, 2);
}
