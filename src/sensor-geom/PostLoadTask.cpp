#include "cref.h"
#include "gamesave.h"
#include "job.h"
#include "sw.h"
#include "tasktoggle.h"
extern "C" SW B_003DD490;
struct LO;
extern "C" void PostLoLoad(LO *plo);
struct SL;
extern "C" void AppendSlEntry(SL *psl, void *pv);
extern "C" s32 FIsCurrentTask(struct TASK *p);
extern "C" int FTaskRunning(TASK *);
extern "C" void ApplyTaskToggles(void *owner, int state, int count, TASKTOGGLE *toggles);
extern "C" void ApplyTaskAnims(JOB *pjob, s32 state, s32 canim, ANIMREC *aanim, s32 fPlay);
extern "C" CRef RefGetGameSaveValue(SAVEPATH *, SAVEDATA *);
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" void func_001A6CA8(TASK *, int);
extern "C" void PostLoadTask(TASK *task)
{
    int i, resolved;
    PostLoLoad(task);
    if (task->job != 0)
        AppendSlEntry((SL *)&task->job->sllist, task);
    resolved = 0;
    for (i = 0; i < task->cprereq; i++) {
        TASK *prereq = (TASK *)PloFindSwObject_thunk(&B_003DD490, 0x105, task->aoidPrereq[i], 0);
        if (prereq != 0)
            task->aprereq[resolved++] = prereq;
    }
    task->cprereq = resolved;
    SAVEPATH *pathEnter = &task->pathEnter;
    SAVEPATH *pathComplete = &task->pathComplete;
    resolved = 0;
    for (i = 0; i < task->cdep; i++) {
        TASK *dependent = (TASK *)PloFindSwObject_thunk(&B_003DD490, 0x105, task->aoidDep[i], 0);
        if (dependent != 0)
            task->adep[resolved++] = dependent;
    }
    task->cdep = resolved;
    if (!FIsCurrentTask(task) && FTaskRunning(task)) {
        ApplyTaskToggles(task, 5, task->ctoggle, task->atoggle);
        ApplyTaskAnims((JOB *)task, 5, task->canim, task->aanim, 1);
    }
    if (task->pathEnter.csym != 0) {
        int cEnter = RefGetGameSaveValue(pathEnter, &B_003D4A60).m_tag.m_n;
        task->cEnter = cEnter;
    }
    if (task->pathComplete.csym != 0) {
        int cComplete = RefGetGameSaveValue(pathComplete, &B_003D4A60).m_tag.m_n;
        task->cComplete = cComplete;
    }
    float limit = task->tLimit;
    if (limit == 0.0f && task->ploMarker == 0)
        return;
    // bits 52 to 55 of grfo are the object's freeze mode
    if ((((s64)task->grfo << 8) >> 60) == 2)
        func_001A6CA8(task, 0);
    unsigned flags = task->grfSw;
    if ((flags ^ 1) & 1)
        task->pgrfentry->grf |= 2;
    else
        task->grfSw = flags | 2;
}
