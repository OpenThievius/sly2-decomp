#include "sly2.h"
#include "stepguard.h"
#include "goalb9.h"
int func_0017D188(GOALB9 *pgoal)
{
    return __builtin_fabsf(GOAL_GUARD(pgoal)->sPath - pgoal->sCrv) < 50.0f;
}
