#include "script.h"
extern "C" PCMDPAUSE *PcmdAllocScript(void *pscript, int type, int arg);
void AddScriptPause(void *pscript, float seconds)
{
    PcmdAllocScript(pscript, PCMDK_Pause, -1)->dtPause = seconds;
}
