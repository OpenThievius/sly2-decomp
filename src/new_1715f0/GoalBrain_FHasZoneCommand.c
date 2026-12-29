/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "goals.h"
#include "guardview.h"

struct BASIC;
int FIsBasicDerivedFrom(struct BASIC *pbasic, int cidBase);

s32 GoalBrain_FHasZoneCommand(struct GOALBRAIN *goal) {
    s32 result;

    result = 0;
    if (FIsBasicDerivedFrom((struct BASIC *)goal->pstep, 0x3C) != 0) {
        result = ((struct ZONEGUARDVIEW *)goal->pstep)->ploCommand != 0;
    }
    return result;
}
