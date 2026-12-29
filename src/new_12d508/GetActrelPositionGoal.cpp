// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "act.h"
#include "sly2.h"
extern "C" void GetActrelPositionGoal(ACT *pact, QW *ppos, VECTOR *pvel)
{
    if (ppos != 0) *ppos = pact->pxf->posGoal;
    if (pvel != 0) {
        pvel->z = 0.0f;
        pvel->y = 0.0f;
        pvel->x = 0.0f;
    }
}
