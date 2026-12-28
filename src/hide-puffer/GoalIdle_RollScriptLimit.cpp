// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "goal.h"
#include "stepguard.h"
#include "goals.h"
extern "C" {
float GRandInRange(float, float);
extern const float RO_002A5594;
void GoalIdle_RollScriptLimit(GOALIDLE *pgoal) {
    if (pgoal->tScriptLimit < RO_002A5594) {
    } else {
        float dtMin = ((STEPGUARD *)pgoal->pstep)->field_0x2CC.gMin;
        if (dtMin == RO_002A5594) {
            pgoal->tScriptLimit = RO_002A5594;
        } else {
            float tNow = g_2dded0.t;
            pgoal->tScriptLimit = tNow + GRandInRange(dtMin, ((STEPGUARD *)pgoal->pstep)->field_0x2CC.gMax);
        }
    }
}
}
