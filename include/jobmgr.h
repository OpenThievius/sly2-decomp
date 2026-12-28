/* SPDX-License-Identifier: GPL-3.0-or-later */
/* JOBMGR, the job manager at g_jobmgr (0x1C bytes: JobMgr_Construct clears it and sets the three ids to -1). ApplyPendingSave and
   RestartAtTaskOid set the ids there, ApplySavedTaskStates looks oidRestart up as a task and stores its job and its own id. state and gadget are the
   arguments of the events it is told of (bevy_camera_follow_activity takes it first). The name is ours. C and C++. */
#ifndef SLY2_JOBMGR_H
#define SLY2_JOBMGR_H
#include "types.h"
struct JOBMGR {
    u8 unknown_0x0[0x4];
    /* 0x04 */ f32 tActivity;  /* UpdateCptn: the last time it reported the player turning the camera (bevy_camera_follow_activity) */
    /* 0x08 */ s32 state;      /* RefuseTaskState: the refused task state, the argument of event 0x27 */
    /* 0x0C */ s32 gadget;     /* UseSlyGadget, UseBentleyGadget (event 0x3C), SetGadgetAcquired (event 0x3B) */
    /* 0x10 */ s32 oidJob;     /* bevy_game_app_job_level_loaded makes the object the world's current job; ApplySavedTaskStates stores the restart task's job */
    /* 0x14 */ s32 oidTask;    /* the same: the current task */
    /* 0x18 */ s32 oidRestart; /* the same: the task to restart at (RestartAtTaskOid) */
};
#if defined(__mips__)
typedef char check_JOBMGR_size[(sizeof(struct JOBMGR) == 0x1C) ? 1 : -1];
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void JobMgr_Construct(JOBMGR *pjobmgr);
}
#endif

#endif
