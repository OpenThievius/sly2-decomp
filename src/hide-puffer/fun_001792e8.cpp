// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
extern "C" int func_001792E8(GOALFOLLOWCRVANIM *pgoal)
{
    int state = pgoal->state;
    int fStuck = 0;
    if (state < 2) {
        if (state >= 0) {
            fStuck = 1;
            if (pgoal->tStuck < 0.0f)
                ; else
                fStuck = 0;
        }
    }
    return fStuck;
}
