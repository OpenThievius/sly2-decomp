#include "script.h"
extern "C" void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid);
extern "C" void AddScriptLeap(void *self, int arg, int value)
{
    ((PCMDVALUE *)PcmdAllocScript((SCRIPT *)self, PCMDK_Leap, arg))->value = value;
}
