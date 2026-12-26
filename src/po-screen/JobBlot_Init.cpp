#include "types.h"
#include "blot.h"
extern "C" void InitLo(JOBBLOT *);
void JobBlot_Init(JOBBLOT *blot)
{
    InitLo(blot);
    blot->fSlowsClock = 1;
}
