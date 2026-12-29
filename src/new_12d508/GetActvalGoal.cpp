// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
#include "xf.h"

extern "C" {
void ResetXfTimeRange(void *palo, XF *pxf);

void GetActvalGoal(ACTVAL *pact) {
    pact->act.pxf->tArrive = pact->tGoal;
    pact->act.pxf->posGoal = pact->posGoal;
    pact->act.pxf->velGoal = pact->velGoal;
    pact->act.pxf->sub = 2;
    ResetXfTimeRange(pact->act.palo, pact->act.pxf);
}
}
