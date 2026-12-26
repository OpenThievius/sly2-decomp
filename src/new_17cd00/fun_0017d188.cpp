#include "sly2.h"
#include "stepguard.h"
#include "goalb9.h"
int func_0017D188(GOALB9 *pgoal)
{
    float diff = ((STEPGUARD *)pgoal->pstep)->sPath - pgoal->sCrv;
    int result = 1;
    if (__builtin_fabsf(diff) < 50.0f) {
    } else
        result = 0;
    return result;
}
