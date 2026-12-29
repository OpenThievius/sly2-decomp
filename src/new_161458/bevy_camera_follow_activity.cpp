#include "sly2.h"
#include "job.h"
#include "sw.h"
extern SW g_sw;
extern char g_difficulty[];
#ifdef __mips__
extern TASK *g_sw_dlTask;
#else
#define g_sw_dlTask (*(TASK * *)&g_sw.dlTask)
#endif
struct JOBMGR;
extern "C" void bevy_game_app_job_level_loaded(JOBMGR *pjobmgr, int msg, void *arg);
struct DIFFICULTY;
extern "C" void OnDifficultyEvent(DIFFICULTY *difficulty, int event, void *sender);
extern "C" void SendTaskEvent(TASK *, int, void *);
extern "C" void OnJobEvent(void *, int, void *);
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg)
{
    bevy_game_app_job_level_loaded(mgr, event, arg);
    OnDifficultyEvent((DIFFICULTY *)g_difficulty, event, arg);
    for (TASK *task = g_sw_dlTask; task != 0; task = task->ptaskNext) {
        if (task->job == g_sw.pjobCurrent)
            SendTaskEvent(task, event, arg);
    }
    if (g_sw.pjobCurrent != 0)
        OnJobEvent(g_sw.pjobCurrent, event, arg);
}
