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
extern "C" void bevy_camera_follow_activity(void *, int, JOB *);
extern "C" void ApplyTaskToggles(JOB *, int, int, void *);
extern "C" void ApplyTaskAnims(JOB *, int, int, void *, int);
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
