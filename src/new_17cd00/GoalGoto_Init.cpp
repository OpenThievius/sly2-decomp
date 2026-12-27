// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "stepguard.h"
#include "goals.h"
#include "sly2.h"
#include "pathzone.h"
extern SW B_003DD490;
extern "C" {
void func_001EEF68(GOALGOTO *pgoal);

void GoalGoto_Init(GOALGOTO *pgoal) {
    func_001EEF68(pgoal);
    pgoal->field_0xA0 = -3.4028235e38f;
    pgoal->state = GOALGOTOSTATE_None;
    pgoal->field_0x38 = -1;
    pgoal->stampPzgraph = B_003DD490.ppzgraph->stamp;
}

}
