#include "types.h"
#include "blot.h"
/* BLOT under the name the symbol of PromptBlot_Init carries */
struct Blot : BLOT {};

extern "C" void InitLo(Blot *);
void PromptBlot_Init(Blot *blot)
{
    InitLo(blot);
    blot->fSlowsClock = 1;
}
