#include "sly2.h"
#include "stepguard.h"
#include "goal.h"
#include "goals.h"
extern "C" int GoalB8_FAtTarget(GOALB8 *pgoal)
{
    return __builtin_fabsf(GOAL_GUARD(pgoal)->sPath - pgoal->sTarget) < 50.0f;
}
