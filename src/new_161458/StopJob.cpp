#include "sly2.h"
#include "sw.h"
#include "job.h"
extern "C" SW B_003DD490;
extern "C" char B_002DEB30;
extern "C" void SetSwCurrentJob(SW *, JOB *);
extern "C" void SetSwRestartTask(SW *, TASK *);
extern "C" LEVELID *PdescHubOfCurrentEpisode(void);
extern "C" int IdCurrentLevel(void);
extern "C" LEVELID *PdescFromLevelRow(int);
extern "C" int FJobRunning(JOB *);
extern "C" void bevy_camera_follow_activity(void *mgr, int event, void *arg);
struct TASKTOGGLE;
extern "C" void ApplyTaskToggles(void *owner, int state, int count, TASKTOGGLE *toggles);
extern "C" void ApplyTaskAnims(JOB *pjob, s32 state, s32 canim, ANIMREC *aanim, s32 fPlay);
extern "C" void StopJob(JOB *job)
{
    SetSwCurrentJob(&B_003DD490, 0);
    TASK *restart = B_003DD490.ptaskRestart;
    if (restart != 0 && restart->job != 0 && restart->job == job)
        SetSwRestartTask(&B_003DD490, 0);
    LEVELID *hub = PdescHubOfCurrentEpisode();
    LEVELID *level = PdescFromLevelRow(IdCurrentLevel());
    if (FSameLevel(hub, level)) {
        B_003DD490.field_0x3C88 = 0x189;
        B_003DD490.field_0x3C8C = -1;
    }
    if (FJobRunning(job)) {
        bevy_camera_follow_activity(&B_002DEB30, 0x22, job);
        ApplyTaskToggles(job, 5, job->ctoggle, job->atoggle);
        ApplyTaskAnims(job, 5, job->canim, job->aanim, job->cause);
        job->HandleSpliceEvent(0x14, 0, 0, 0, 0);
    }
}
