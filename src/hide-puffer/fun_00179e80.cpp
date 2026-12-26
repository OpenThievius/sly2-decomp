// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "goal.h"
#include "stepguard.h"
#include "goals.h"
extern "C" {
float GRandInRange(float, float);
extern const float RO_002A5594;
void func_00179E80(GOALIDLE *self) {
    if (self->tScriptLimit < RO_002A5594) {
    } else {
        float limit = ((STEPGUARD *)self->pstep)->field_0x2CC.gMin;
        if (limit == RO_002A5594) {
            self->tScriptLimit = RO_002A5594;
        } else {
            float base = g_2dded0.t;
            self->tScriptLimit = base + GRandInRange(limit, ((STEPGUARD *)self->pstep)->field_0x2CC.gMax);
        }
    }
}
}
