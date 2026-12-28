#include "script.h"
extern "C" void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid);
extern "C" void AddScriptPause(void *pscript, float seconds)
{
    ((PCMDPAUSE *)PcmdAllocScript((SCRIPT *)pscript, PCMDK_Pause, -1))->dtPause = seconds;
}
