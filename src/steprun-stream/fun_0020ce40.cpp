#include "guard.h"
extern "C" void SetFallCheckState(FALLCHECK *, int);
void func_0020CE40(FALLCHECK *pfallcheck)
{
    pfallcheck->state = -1;
    pfallcheck->fEnabled = 1;
    SetFallCheckState(pfallcheck, 0);
}
