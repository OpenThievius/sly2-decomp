// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "job.h"
#include "rumble.h"
struct JOBMGR;
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
extern "C" void CGc_Shutdown(DL *list);
extern "C" void ShutdownSwFrames(void *);
extern "C" void ClearDifficultySuckPaths_thunk(void *);
struct CM;
extern "C" void bevy_camera_cm_14d650(CM *pcm);
struct SNDSYSTEM;
extern "C" void ResetSnd(SNDSYSTEM *psnd);
extern "C" void ClearBitmapUploads();
void SetRumbleRums(RUMBLE *, RUMS);
void FreeSw();
extern "C" char g_jobmgr[], B_002E0CCC[];
extern "C" DL g_gc;
extern "C" CM g_cm;
extern "C" SNDSYSTEM g_sndsystem;
struct STEPGUARD;
extern "C" STEPGUARD *B_002DD648;
extern "C" int g_prhythm, g_2dfb80, g_grfPadSelect, g_alevelid, g_aiepisodeLevel, B_003E1C48, g_asavepathLevel, g_alevelidEpisode, B_003DD48C;
extern "C" void *g_2e1e40, *g_2f7900, *g_2dd5bc, *g_phubActive;
extern "C" void ShutdownSwForLoad(SW *sw)
{
    bevy_camera_follow_activity((JOBMGR *)g_jobmgr, 1, 0);
    JOB *pjob = sw->pjobPending;
    if (pjob) {
        EndJob(pjob);
        sw->pjobPending = 0;
    }
    CGc_Shutdown(&g_gc);
    ShutdownSwFrames(sw);
    ClearDifficultySuckPaths_thunk(g_jobmgr);
    bevy_camera_cm_14d650(&g_cm);
    ResetSnd(&g_sndsystem);
    ClearBitmapUploads();
    SetRumbleRums((RUMBLE *)B_002E0CCC, RUMS_StoppingToIdle);
    g_2e1e40 = 0;
    g_2f7900 = 0;
    g_2dd5bc = 0;
    B_002DD648 = 0;
    g_phubActive = 0;
    g_prhythm = 0;
    g_2dfb80 = 0;
    g_grfPadSelect = 0;
    g_alevelid = 0;
    g_aiepisodeLevel = 0;
    B_003E1C48 = 0;
    g_asavepathLevel = 0;
    g_alevelidEpisode = 0;
    B_003DD48C = 0;
    FreeSw();
}
