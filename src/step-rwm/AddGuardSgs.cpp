// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
struct JOBMGR;
struct ENTRY { int sgs; int activity; };
extern "C" {
void SetGuardGrfsgs(STEPGUARD *, u64);
int FIsSgsInGrfsgs(s64 grfsgs, int sgs);
u64 GrfsgsFromSgs(int);
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
extern JOBMGR g_jobmgr[];
extern ENTRY D_002C3D98[];
}
extern "C" void AddGuardSgs(STEPGUARD *pguard, int sgs)
{
    u64 grfNew = GrfsgsFromSgs(sgs);
    SetGuardGrfsgs(pguard, pguard->grfsgs | grfNew);
    int sgsNone = -1;
    int *argv[2];
    argv[0] = &sgs;
    argv[1] = &sgsNone;
    pguard->HandleSpliceEvent(7, 0, 2, (sptr)argv, 0);
    for (unsigned index = 0; index < 2; index++) {
        if (FIsSgsInGrfsgs(grfNew, D_002C3D98[index].sgs))
            bevy_camera_follow_activity(g_jobmgr, D_002C3D98[index].activity, pguard);
    }
}
