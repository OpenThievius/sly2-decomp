#include "sly2.h"
#ifndef __mips__
#include "sw.h"
extern SW B_003DD490;
#endif
struct TASK { u8 unknown_0x0[0x7C]; void *job; u8 unknown_0x80[0x88 - 0x80]; TASK *next; };
#include "sw.h"
extern SW B_003DD490;
extern char B_002DE578[];
#ifdef __mips__
extern TASK *B_003E0F90;
#else
#define B_003E0F90 (*(TASK * *)&B_003DD490.dlTask)
#endif
extern "C" void bevy_game_app_job_level_loaded(void *, int, void *);
extern "C" void OnDifficultyEvent(void *, int, void *);
extern "C" void SendTaskEvent(TASK *, int, void *);
extern "C" void OnJobEvent(void *, int, void *);
extern "C" void bevy_camera_follow_activity(void *mgr, int event, void *arg)
{
    bevy_game_app_job_level_loaded(mgr, event, arg);
    OnDifficultyEvent(B_002DE578, event, arg);
    for (TASK *task = B_003E0F90; task != 0; task = task->next) {
        if (task->job == B_003DD490.pjobCurrent)
            SendTaskEvent(task, event, arg);
    }
    if (B_003DD490.pjobCurrent != 0)
        OnJobEvent(B_003DD490.pjobCurrent, event, arg);
}
