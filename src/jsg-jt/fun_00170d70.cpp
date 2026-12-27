#include "script.h"
extern "C" PCMDVALUE *PcmdAllocScript(void *self, int type, int arg);
void func_00170D70(void *self, int arg, int value)
{
    PcmdAllocScript(self, PCMDK_Leap, arg)->value = value;
}
