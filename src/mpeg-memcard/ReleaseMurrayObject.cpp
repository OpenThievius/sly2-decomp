// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
#include "carry.h"
#include "stepguard.h"
#include "so_api.h"
extern const QW D_002C09E0;
extern const QW g_2a2dd0;
extern "C" {
void DetachMurrayObject(MURRAY *);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void NotifyGuardDropped(STEPGUARD *guard);
void SetSmaGoal__FP3SMA3OID(SMA *, int);
struct LO;
QW bevy_camera_follow_track_heading_weight(LO *from, LO *to, QW vector);
}

extern "C" void ReleaseMurrayObject(MURRAY *pmurray)
{
    if (pmurray->state == MURRAYS_Mash) {
        if (pmurray->psmaPartner != 0)
            SetSmaGoal__FP3SMA3OID(pmurray->psmaPartner, 0x1CA);
        return;
    }
    LO *ploCarried = pmurray->ploCarried;
    if (ploCarried == 0) return;
    if (pmurray->state == MURRAYS_Lift && pmurray->field_0x1450 == 0) {
        ploCarried->HandleSpliceEvent(6, 0, 0, 0, 0);
        pmurray->ploCarried = 0;
        return;
    }
    DetachMurrayObject(pmurray);
    SO *pso = ((CARRY *)pmurray->ploCarried)->pso;
    if (FIsBasicDerivedFrom(pso, CID_STEPGUARD) != 0)
        NotifyGuardDropped((STEPGUARD *)pso);
    else
        SetSoImpactKind((SO *)pso, 1);
    switch (pmurray->state) {
    case MURRAYS_Carry:
        pso->Slot35(bevy_camera_follow_track_heading_weight(pmurray, 0, D_002C09E0));
        break;
    case MURRAYS_Jump:
    case MURRAYS_Lift:
    case MURRAYS_ThrowAim:
    case MURRAYS_Throw:
        pso->Slot35(g_2a2dd0);
        break;
    }
    pmurray->ploCarried = 0;
}
