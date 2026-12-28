#include "types.h"
#include "blot.h"
extern "C" void InitLo(BLOT *);
extern "C" void PromptBlot_Init(BLOT *blot)
{
    InitLo(blot);
    blot->fSlowsClock = 1;
}
