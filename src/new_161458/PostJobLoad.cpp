#include "sw.h"
#include "sly2.h"
#include "gamesave.h"
#include "cref.h"
#include "job.h"
extern SW B_003DD490;
extern "C" void PostLoLoad(JOB *);
extern "C" int FIsCurrentJob(JOB *);
extern "C" int FJobRunning(JOB *);
extern "C" void ApplyTaskToggles(JOB *, int, int, void *);
extern "C" void ApplyTaskAnims(JOB *, int, int, void *, int);
extern "C" CRef RefGetGameSaveValue(void *, SAVEDATA *);
extern "C" int PvFindSaveVar(void *, void *, SAVEDATA *);
extern "C" void *PloFindSwObject_thunk(void *, int, int, int);
void PostJobLoad(JOB *job)
{
    char *base;
    PostLoLoad(job);
    if (!FIsCurrentJob(job) && FJobRunning(job)) {
        ApplyTaskToggles(job, 5, job->ctoggle, job->atoggle);
        ApplyTaskAnims(job, 5, job->canim, job->aanim, 1);
    }
    s32 *pathStart = job->pathStart;
    if (pathStart[0] != 0) {
        int start = RefGetGameSaveValue(pathStart, &B_003D4A60).m_tag.m_n;
        job->count = start;
    }
    s32 *pathTime = job->pathTime;
    if (pathTime[0] != 0) {
        float time = RefGetGameSaveValue(pathTime, &B_003D4A60).m_tag.m_g;
        job->tJob = time;
    }
    base = ((char *)&B_003DD490.savevars);
    job->saveVar = PvFindSaveVar(base, job->pathVar, &B_003D4A60);
    if (job->field_0xAC != -1)
        job->field_0xB8 = PloFindSwObject_thunk(base - 0x3A18, 0x405, job->field_0xAC, 0);
    job->field_0xBC = PloFindSwObject_thunk(base - 0x3A18, 0x405, 0x379, 0);
}
