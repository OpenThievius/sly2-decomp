#include "sly2.h"
#include "job.h"
#include "causescope.h"
/* cref.h's CRef without its members: the result and the argument are released by the explicit CRef_Destruct calls. */
struct CRefX { int tagk; int n; CRefX() {} CRefX(const CRefX &); };
#include "sw.h"
extern "C" {
extern SW B_003DD490;
extern const char RO_002A5238[]; // "oidPoCurrent"
void CRef_Destruct(CRefX *);
int IdCurrentLevel(void);
LEVELID *PdescFromLevelRow(int);
void RequestTransition(SW *, LEVELID *, int, int, int, int);
void SetCurrentJob(JOB *);
void SetTaskState(TASK *, int);
void func_001D8B20(CRefX *, CRefX *, const char *, int);
void RestartAtTask(TASK *task)
{
    CAUSESCOPE holdTask(task, 2, 0);
    CAUSESCOPE holdJob(task->job, 2, 0);
    if (task->job != B_003DD490.pjobCurrent) {
        if (B_003DD490.pjobCurrent != 0) {
            CAUSESCOPE holdCur(B_003DD490.pjobCurrent, 2, 0);
            EndJob(B_003DD490.pjobCurrent);
        }
        if (task->job != 0)
            SetCurrentJob(task->job);
    }
    SetTaskState(task, 1);
    SwitchCurrentTask(task);
    int oidPo = task->field_0xC0;
    if (oidPo != -1) {
        CRefX result;
        CRefX value;
        value.tagk = 0x15; // TAGK_S32
        value.n = oidPo;
        func_001D8B20(&result, &value, RO_002A5238, 0);
        CRef_Destruct(&result);
        CRef_Destruct(&value);
    }
    int grfTransition = 4;
    int oidSpawn = task->oidSpawn == -1 ? OID_SPAWN_DEFAULT : task->oidSpawn;
    if (B_003DD490.field_0x3E38 != 0 && (task->levelRow == -1 || task->levelRow == IdCurrentLevel()))
        grfTransition = 0x24;
    RequestTransition(&B_003DD490, PdescFromLevelRow(task->levelRow), oidSpawn, -1, grfTransition, 0x30A);
}
}
