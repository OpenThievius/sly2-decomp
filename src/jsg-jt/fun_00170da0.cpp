#include "script.h"
extern "C" PCMDVALUE *PcmdAllocScript(void *self, int type, int arg);
void func_00170DA0(void *self, int arg, int value)
{
    PcmdAllocScript(self, PCMDK_Anim, arg)->value = value;
}
