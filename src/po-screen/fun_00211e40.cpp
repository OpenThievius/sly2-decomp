#include "types.h"
#include "blot.h"
extern "C" void InitLo(BLOT *);
extern "C" void func_00211E40(BLOT *blot)
{
    InitLo(blot);
    blot->fSlowsClock = 1;
}
