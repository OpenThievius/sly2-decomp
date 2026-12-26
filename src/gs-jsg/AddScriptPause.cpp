#include "script.h"
extern "C" PCMDPAUSE *PcmdAllocScript(void *self, int type, int arg);
void AddScriptPause(void *self, float seconds)
{
    PcmdAllocScript(self, 5, -1)->dtPause = seconds;
}
