#include "sly2.h"
#include "job.h"
#include "causescope.h"
/* The reference cell, 8 bytes: the declared copy constructor makes it a BLKmode aggregate in g++ 2.95 (a 16-byte stack slot,
   returned through memory) as in retail (docs/contributing/exceptions.md "Frames"). */
struct CRefX { int tagk; int n; CRefX() {} CRefX(const CRefX &); };
#include "sw.h"
extern "C" {
extern SW B_003DD490;
extern const char RO_002A5238[];
void CRef_Destruct(CRefX *);
void EndJob(JOB *);
int IdCurrentLevel(void);
int PdescFromLevelRow(int);
void RequestTransition(SW *, int, int, int, int, int);
void SetCurrentJob(JOB *);
void SetTaskState(TASK *, int);
extern "C" void SwitchCurrentTask(TASK *);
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
    int value = task->field_0xC0;
    if (value != -1) {
        CRefX result;
        CRefX arg;
        arg.tagk = 0x15;
        arg.n = value;
        func_001D8B20(&result, &arg, RO_002A5238, 0);
        CRef_Destruct(&result);
        CRef_Destruct(&arg);
    }
    int mode = 4;
    int row = task->oidSpawn == -1 ? 0x189 : task->oidSpawn;
    if (B_003DD490.field_0x3E38 != 0 && (task->levelRow == -1 || task->levelRow == IdCurrentLevel()))
        mode = 0x24;
    RequestTransition(&B_003DD490, PdescFromLevelRow(task->levelRow), row, -1, mode, 0x30A);
}
}
