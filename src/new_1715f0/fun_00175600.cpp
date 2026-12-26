#include "sly2.h"
#include "goals.h"
extern "C" void func_001EEF98();
extern "C" int func_001EF0A8(GOALREACT *);
extern "C" int FGoalAnimDone(GOAL *);
extern "C" void func_00175488(GOALREACT *, int);
extern "C" void func_00175600(GOALREACT *goal)
{
    func_001EEF98();
    for (;;) {
        if (func_001EF0A8(goal) != 0)
            return;
        int state = goal->state;
        switch (state) {
        case 0:
            if (goal->fHit != 0)
                func_00175488(goal, 1);
            else if (FGoalAnimDone(goal->pgoalChild) != 0)
                func_00175488(goal, -1);
            break;
        case 1:
            if (FGoalAnimDone(goal->pgoalChild) != 0)
                func_00175488(goal, -1);
            break;
        }
        if (state == goal->state)
            break;
    }
}
