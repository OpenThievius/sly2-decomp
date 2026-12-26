#include "sly2.h"
#include "stepguard.h"
#include "goal.h"
#include "goals.h"
int func_0017CE30(GOALB8 *pgoal)
{
    float diff = ((STEPGUARD *)pgoal->pstep)->sPath - pgoal->sTarget;
    int result = 1;
    if (__builtin_fabsf(diff) < 50.0f) {
    } else
        result = 0;
    return result;
}
