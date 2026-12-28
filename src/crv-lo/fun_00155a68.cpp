// SPDX-License-Identifier: GPL-3.0-or-later
#include "goalpost.h"
struct VOLUME;
extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
int FVolumeContainsPoint(VOLUME *, QW);

/* PloPostSide */
LO *func_00155A68(GOALPOSTWATCH *pgoal)
{
    POSTPAIR *ppost = pgoal->ppost;
    if (FVolumeContainsPoint((VOLUME *)ppost->pvolumeA, PosLoWorld(pgoal->ploTarget)) != 0
        || FVolumeContainsPoint((VOLUME *)pgoal->ppost->pvolumeB, PosLoWorld(pgoal->ploTarget)) == 0) {
        return pgoal->ppost->ploA;
    }
    return pgoal->ppost->ploB;
}
}
