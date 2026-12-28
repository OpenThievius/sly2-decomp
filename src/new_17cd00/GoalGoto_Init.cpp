// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "pathzone.h"
extern SW g_sw;
extern "C" {
void Goal_Init(GOALGOTO *pgoal);

void GoalGoto_Init(GOALGOTO *pgoal) {
    Goal_Init(pgoal);
    pgoal->tReplan = -3.4028235e38f;
    pgoal->state = GOALGOTOSTATE_None;
    pgoal->field_0x38 = -1;
    pgoal->stampPzgraph = g_sw.ppzgraph->stamp;
}

}
