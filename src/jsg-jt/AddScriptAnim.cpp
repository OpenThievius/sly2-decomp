#include "script.h"
extern "C" void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid);
extern "C" void AddScriptAnim(void *self, int arg, int value)
{
    ((PCMDVALUE *)PcmdAllocScript((SCRIPT *)self, PCMDK_Anim, arg))->value = value;
}
