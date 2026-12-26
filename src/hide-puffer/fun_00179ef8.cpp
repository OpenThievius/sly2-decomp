// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "goal.h"
#include "stepguard.h"
#include "goals.h"
extern "C" {
float GRandInRange(float, float);
extern const float RO_002A5598;
void func_00179EF8(GOALIDLE *self) {
    if (self->tWaitLimit < RO_002A5598) {
    } else {
        float limit = ((STEPGUARD *)self->pstep)->field_0x2D4.gMin;
        if (limit == RO_002A5598) {
            self->tWaitLimit = RO_002A5598;
        } else {
            float base = g_2dded0.t;
            self->tWaitLimit = base + GRandInRange(limit, ((STEPGUARD *)self->pstep)->field_0x2D4.gMax);
        }
    }
}
}
