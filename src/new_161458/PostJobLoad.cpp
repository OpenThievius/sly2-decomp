#include "sw.h"
#include "sly2.h"
#include "gamesave.h"
#include "cref.h"
extern SW B_003DD490;
struct JOB { u8 unknown_0x0[0x7C]; int cStart; u8 unknown_0x80[0xC]; int ctoggle; void *atoggle; int canim; void *aanim; u8 unknown_0x9C[8]; float tJob; int saveVar; int oidAseg; u8 unknown_0xB0[8]; int ploAseg; int ploAsegDone; u8 unknown_0xC0[0x10]; char pathStart[0x10]; char pathTime[8]; char pathVar[8]; };
extern "C" void PostLoLoad(JOB *);
extern "C" int FIsCurrentJob(JOB *);
extern "C" int FJobRunning(JOB *);
extern "C" void ApplyTaskToggles(JOB *, int, int, void *);
extern "C" void ApplyTaskAnims(JOB *, int, int, void *, int);
extern "C" CRef RefGetGameSaveValue(void *, SAVEDATA *);
extern "C" int PvFindSaveVar(void *, void *, SAVEDATA *);
extern "C" int PloFindSwObject_thunk(void *, int, int, int);
void PostJobLoad(JOB *job)
{
    char *base;
    PostLoLoad(job);
    if (!FIsCurrentJob(job) && FJobRunning(job)) {
        ApplyTaskToggles(job, 5, job->ctoggle, job->atoggle);
        ApplyTaskAnims(job, 5, job->canim, job->aanim, 1);
    }
    char *pathStart = job->pathStart;
    if (*(int *)pathStart != 0) {
        int start = RefGetGameSaveValue(pathStart, &B_003D4A60).m_tag.m_n;
        job->cStart = start;
    }
    char *pathTime = job->pathTime;
    if (*(int *)pathTime != 0) {
        float time = RefGetGameSaveValue(pathTime, &B_003D4A60).m_tag.m_g;
        job->tJob = time;
    }
    base = ((char *)&B_003DD490.savevars);
    job->saveVar = PvFindSaveVar(base, job->pathVar, &B_003D4A60);
    if (job->oidAseg != -1)
        job->ploAseg = PloFindSwObject_thunk(base - 0x3A18, 0x405, job->oidAseg, 0);
    job->ploAsegDone = PloFindSwObject_thunk(base - 0x3A18, 0x405, 0x379, 0);
}
