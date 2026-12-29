#include "sly2.h"
#include "sw.h"
#include "job.h"
struct JOBMGR;
extern "C" SW g_sw;
extern "C" char g_jobmgr;
extern "C" void SetSwCurrentJob(SW *, JOB *);
extern "C" void SetSwRestartTask(SW *, TASK *);
extern "C" void *PdescHubOfCurrentEpisode(void);
extern "C" int IdCurrentLevel(void);
extern "C" LEVELID *PdescFromLevelRow(int);
extern "C" int FJobRunning(JOB *);
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
struct TASKTOGGLE;
extern "C" void ApplyTaskToggles(void *owner, int state, int count, TASKTOGGLE *toggles);
extern "C" void ApplyTaskAnims(JOB *pjob, s32 state, s32 canim, ANIMREC *aanim, s32 fPlay);
extern "C" void StopJob(JOB *job)
{
    SetSwCurrentJob(&g_sw, 0);
    TASK *restart = g_sw.ptaskRestart;
    if (restart != 0 && restart->job != 0 && restart->job == job)
        SetSwRestartTask(&g_sw, 0);
    LEVELID *hub = (LEVELID *)PdescHubOfCurrentEpisode();
    LEVELID *level = PdescFromLevelRow(IdCurrentLevel());
    if (FSameLevel(hub, level)) {
        g_sw.field_0x3C88 = 0x189;
        g_sw.field_0x3C8C = -1;
    }
    if (FJobRunning(job)) {
        bevy_camera_follow_activity((JOBMGR *)&g_jobmgr, 0x22, job);
        ApplyTaskToggles(job, 5, job->ctoggle, job->atoggle);
        ApplyTaskAnims(job, 5, job->canim, job->aanim, job->cause);
        job->HandleSpliceEvent(0x14, 0, 0, 0, 0);
    }
}
