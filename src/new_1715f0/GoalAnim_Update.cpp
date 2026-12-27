#include "goals.h"
extern "C" void func_001EEF98();
extern "C" int FDoneAnimref(ANIMREF *);
extern "C" void GoalAnim_SetState(GOALANIM *, int);
extern "C" void GoalAnim_Update(GOALANIM *goal)
{
    func_001EEF98();
    int state;
    do {
        state = goal->state;
        if (state == 0 && FDoneAnimref(goal->panimref))
            GoalAnim_SetState(goal, 1);
    } while (state != goal->state);
}
