// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "goals.h"
extern "C" void func_001EEF98();
extern "C" int func_001EF0A8(GOALREACT *);
extern "C" int FGoalAnimDone(GOAL *);
extern "C" void func_00175488(GOALREACT *, int);
extern "C" void func_00175600(GOALREACT *pgoal)
{
    func_001EEF98();
    for (;;) {
        if (func_001EF0A8(pgoal) != 0)
            return;
        int state = pgoal->state;
        switch (state) {
        case 0:
            if (pgoal->fHit != 0)
                func_00175488(pgoal, 1);
            else if (FGoalAnimDone(pgoal->pgoalChild) != 0)
                func_00175488(pgoal, -1);
            break;
        case 1:
            if (FGoalAnimDone(pgoal->pgoalChild) != 0)
                func_00175488(pgoal, -1);
            break;
        }
        if (state == pgoal->state)
            break;
    }
}
