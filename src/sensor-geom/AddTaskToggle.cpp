#include "job.h"
#include "tasktoggle.h"
extern "C" {
int func_00162050(void *);
void AddTaskToggle(TASK *task, int oid, void *pstates, int oidParent, int levelRow) {
    if (task->field_0x50 == 0) {
        int index = task->ctoggle;
        if (index < JOB_ENTRY_MAX) {
            TASKTOGGLE *toggle = &task->atoggle[index];
            task->ctoggle = index + 1;
            toggle->oid = oid;
            toggle->oidParent = oidParent;
            toggle->grfState = func_00162050(pstates);
            toggle->levelRow = levelRow;
        }
    }
}
}
