#include "script.h"
extern "C" void *PcmdAllocScript(struct SCRIPT *script, s32 type, s32 oid);
extern "C" void func_00170D70(void *self, int arg, int value)
{
    ((PCMDVALUE *)PcmdAllocScript((SCRIPT *)self, PCMDK_Leap, arg))->value = value;
}
