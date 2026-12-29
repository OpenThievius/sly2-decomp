// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "goal.h"
#include "stepguard.h"
#include "goals.h"
extern "C" {
float GRandInRange(float, float);
extern const float RO_002A5598;
void GoalIdle_RollWaitLimit(GOALIDLE *pgoal) {
    if (pgoal->tWaitLimit < RO_002A5598) {
    } else {
        float dtMin = ((STEPGUARD *)pgoal->pstep)->field_0x2D4.gMin;
        if (dtMin == RO_002A5598) {
            pgoal->tWaitLimit = RO_002A5598;
        } else {
            float tNow = g_2dded0.t;
            pgoal->tWaitLimit = tNow + GRandInRange(dtMin, ((STEPGUARD *)pgoal->pstep)->field_0x2D4.gMax);
        }
    }
}
}
