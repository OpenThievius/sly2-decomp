#include "sly2.h"
#include "job.h"
#include "causescope.h"
#include "sw.h"
#include "cref.h"
extern "C" {
extern SW g_sw;
extern const char RO_002A5238[]; // "oidPoCurrent"
int IdCurrentLevel(void);
LEVELID *PdescFromLevelRow(int);
void RequestTransition(SW *sw, void *level, int spawnId, int spawnParentId, unsigned flags, int blotId);
void SetCurrentJob(struct JOB *pjob);
void SetTaskState(TASK *, int);
extern "C" CRef SetSaveValueByName(const CRef &value, const char *first, ...);
void RestartAtTask(TASK *task)
{
    CAUSESCOPE holdTask(task, 2, 0);
    CAUSESCOPE holdJob(task->job, 2, 0);
    if (task->job != g_sw.pjobCurrent) {
        if (g_sw.pjobCurrent != 0) {
            CAUSESCOPE holdCur(g_sw.pjobCurrent, 2, 0);
            EndJob(g_sw.pjobCurrent);
        }
        if (task->job != 0)
            SetCurrentJob(task->job);
    }
    SetTaskState(task, 1);
    SwitchCurrentTask(task);
    int oidPo = task->field_0xC0;
    if (oidPo != -1) {
        SetSaveValueByName(CRef(oidPo, TAGK_S32), RO_002A5238, 0);
    }
    int grfTransition = 4;
    int oidSpawn = task->oidSpawn == -1 ? OID_SPAWN_DEFAULT : task->oidSpawn;
    if (g_sw.field_0x3E38 != 0 && (task->levelRow == -1 || task->levelRow == IdCurrentLevel()))
        grfTransition = 0x24;
    RequestTransition(&g_sw, PdescFromLevelRow(task->levelRow), oidSpawn, -1, grfTransition, 0x30A);
}
}
