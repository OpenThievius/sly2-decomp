// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
#include "carry.h"
#include "stepguard.h"
extern const QW D_002C09D0;
extern const QW g_2a2dd0;
extern "C" void DetachMurrayObject(MURRAY *);
struct BASIC;
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" void func_00209FB8(LO *);
struct LO;
extern "C" QW bevy_camera_follow_track_heading_weight(LO *from, LO *to, QW vector);
extern "C" void func_001F7A68(LO *, int);

extern "C" void func_001B7AE8(MURRAY *pmurray)
{
    DetachMurrayObject(pmurray);
    LO *ploThrown = ((CARRY *)pmurray->ploCarried)->pso;
    pmurray->ploCarried = 0;
    if ((int)(ploThrown->grfo >> 60) & 1) {
        if (FIsBasicDerivedFrom(ploThrown, CID_STEPGUARD))
            func_00209FB8(ploThrown);
        QW velocity = bevy_camera_follow_track_heading_weight(pmurray, 0, D_002C09D0);
        ploThrown->Slot35(velocity);
        ploThrown->Slot36(g_2a2dd0);
        func_001F7A68(ploThrown, 3);
    }
}
