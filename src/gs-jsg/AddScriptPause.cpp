#include "script.h"
extern "C" PCMDPAUSE *PcmdAllocScript(void *pscript, int type, int arg);
void AddScriptPause(void *pscript, float seconds)
{
    PcmdAllocScript(pscript, 5, -1)->dtPause = seconds;
}
