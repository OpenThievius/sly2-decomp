#include "types.h"
#include "blot.h"
/* BLOT under its own name, so PromptBlot_Init keeps its symbol */
struct Blot : BLOT {};

extern "C" void InitLo(Blot *);
void PromptBlot_Init(Blot *blot)
{
    InitLo(blot);
    blot->fSlowsClock = 1;
}
