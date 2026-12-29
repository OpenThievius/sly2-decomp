/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pzo_hide.h"

struct MURRAY;
struct LO;

struct BASIC;
int FIsBasicDerivedFrom(struct BASIC *pbasic, int cidBase);
void StartMurrayLift(struct MURRAY *pmurray, struct LO *plo);
void AttachPt_OnGrab(struct LIFTPT *, void *);

void LiftPt_OnGrab(struct LIFTPT *lift, void *pmurray) {
    AttachPt_OnGrab(lift, pmurray);
    if (FIsBasicDerivedFrom(pmurray, 0x36) != 0) {
        StartMurrayLift(pmurray, (struct LO *)lift);
    }
}
