#include "sw.h"
#include "sly2.h"
#include "gamesave.h"
#include "cref.h"
#include "job.h"
extern SW B_003DD490;
struct LO;
extern "C" void PostLoLoad(LO *plo);
extern "C" s32 FIsCurrentJob(struct JOB *p);
extern "C" int FJobRunning(JOB *);
struct TASKTOGGLE;
extern "C" void ApplyTaskToggles(void *owner, int state, int count, TASKTOGGLE *toggles);
extern "C" void ApplyTaskAnims(JOB *pjob, s32 state, s32 canim, ANIMREC *aanim, s32 fPlay);
extern "C" CRef RefGetGameSaveValue(void *, SAVEDATA *);
extern "C" int PvFindSaveVar(void *, void *, SAVEDATA *);
struct LO;
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
void PostJobLoad(JOB *job)
{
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
    job->saveVar = PvFindSaveVar(&B_003DD490.savevars, job->pathVar, &B_003D4A60);
    if (job->oidBlotComplete != -1)
        job->pblotComplete = (BLOT *)PloFindSwObject_thunk(&B_003DD490, 0x405, job->oidBlotComplete, 0);
    job->pblotEnd = (BLOT *)PloFindSwObject_thunk(&B_003DD490, 0x405, 0x379, 0);
}
