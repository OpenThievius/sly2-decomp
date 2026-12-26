// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
#include "xf.h"

extern "C" {
void func_0022C818(ALO *palo, XF *pxf);        /* extern */

void func_0012E010(ACTVAL *pact) {
    pact->act.pxf->tArrive = pact->tGoal;
    pact->act.pxf->posGoal = pact->posGoal;
    pact->act.pxf->velGoal = pact->velGoal;
    pact->act.pxf->sub = 2;
    func_0022C818(pact->act.palo, pact->act.pxf);
}

}
