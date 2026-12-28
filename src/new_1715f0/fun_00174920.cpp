#include "types.h"
#include "goals.h"
extern "C" void func_001EEF68(GOALANIM *);
extern "C" void func_00174920(GOALANIM *goal)
{
    func_001EEF68(goal);
    goal->sgs = 0;
    goal->state = -1;
}
