// SPDX-License-Identifier: GPL-3.0-or-later
#include "goalpost.h"
extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
int func_00227C90(LO *, QW);

/* PloPostSide */
LO *func_00155A68(GOALPOSTWATCH *pgoal)
{
    POSTPAIR *ppost = pgoal->ppost;
    if (func_00227C90(ppost->pvolumeA, PosLoWorld(pgoal->ploTarget)) != 0
        || func_00227C90(pgoal->ppost->pvolumeB, PosLoWorld(pgoal->ploTarget)) == 0) {
        return pgoal->ppost->ploA;
    }
    return pgoal->ppost->ploB;
}
}
