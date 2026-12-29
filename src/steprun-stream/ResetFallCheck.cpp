#include "guard.h"
extern "C" void ResetFallCheck(FALLCHECK *pfallcheck)
{
    pfallcheck->state = -1;
    pfallcheck->fEnabled = 1;
    SetFallCheckState(pfallcheck, 0);
}
