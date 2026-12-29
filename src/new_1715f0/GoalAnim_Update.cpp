#include "goals.h"
#include "guard.h"
extern "C" void GoalAnim_SetState(GOALANIM *, int);
extern "C" void GoalAnim_Update(GOALANIM *goal)
{
    Goal_Update(goal);
    int state;
    do {
        state = goal->state;
        if (state == 0 && FDoneAnimref(goal->panimref))
            GoalAnim_SetState(goal, 1);
    } while (state != goal->state);
}
