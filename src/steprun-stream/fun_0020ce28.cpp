#include "guard.h"
extern "C" void func_0020CE28(void* pvFallcheck, int pguard)
{
    FALLCHECK *pfallcheck = (FALLCHECK *)pvFallcheck;
    pfallcheck->pguard = (STEPGUARD *)pguard;
    pfallcheck->state = -1;
    pfallcheck->fEnabled = 1;
}
