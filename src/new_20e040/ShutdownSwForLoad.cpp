// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sw.h"
#include "job.h"
#include "rumble.h"
extern "C" void bevy_camera_follow_activity(void *mgr, int event, void *arg);
extern "C" void CGc_Shutdown(DL *list);
extern "C" void func_001FF830(void *);
extern "C" void ClearDifficultySuckPaths_thunk(void *);
struct CM;
extern "C" void bevy_camera_cm_14d650(CM *pcm);
struct SNDSYSTEM;
extern "C" void ResetSnd(SNDSYSTEM *psnd);
extern "C" void func_001EC7E8();
void SetRumbleRums(RUMBLE *, RUMS);
void FreeSw();
extern "C" char B_002DEB30[], B_002E0CCC[];
extern "C" DL B_003D9E70;
extern "C" CM B_002DDF40;
extern "C" SNDSYSTEM B_003DD040;
struct STEPGUARD;
extern "C" STEPGUARD *B_002DD648;
extern "C" int B_002DE570, g_2dfb80, B_002DFBC4, B_003E1C40, B_003E1C44, B_003E1C48, B_003E1C4C, B_003E1C50, B_003DD48C;
extern "C" void *g_2e1e40, *g_2f7900, *g_2dd5bc, *B_003D4A54;
extern "C" void ShutdownSwForLoad(SW *sw)
{
    bevy_camera_follow_activity(B_002DEB30, 1, 0);
    JOB *pjob = sw->pjobPending;
    if (pjob) {
        EndJob(pjob);
        sw->pjobPending = 0;
    }
    CGc_Shutdown(&B_003D9E70);
    func_001FF830(sw);
    ClearDifficultySuckPaths_thunk(B_002DEB30);
    bevy_camera_cm_14d650(&B_002DDF40);
    ResetSnd(&B_003DD040);
    func_001EC7E8();
    SetRumbleRums((RUMBLE *)B_002E0CCC, RUMS_StoppingToIdle);
    g_2e1e40 = 0;
    g_2f7900 = 0;
    g_2dd5bc = 0;
    B_002DD648 = 0;
    B_003D4A54 = 0;
    B_002DE570 = 0;
    g_2dfb80 = 0;
    B_002DFBC4 = 0;
    B_003E1C40 = 0;
    B_003E1C44 = 0;
    B_003E1C48 = 0;
    B_003E1C4C = 0;
    B_003E1C50 = 0;
    B_003DD48C = 0;
    FreeSw();
}
