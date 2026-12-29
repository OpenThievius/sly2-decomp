#include "script.h"
extern "C" void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid);
extern "C" void AddScriptAlarm(void *self, int arg, int value)
{
    ((PCMDVALUE *)PcmdAllocScript((SCRIPT *)self, PCMDK_Alarm, arg))->value = value;
}
