#include "pzo_hide.h"
extern "C" const float D_FLT_002BE87C;

extern "C" void func_001813F0(CHASER *pchaser, float scale)
{
    pchaser->speedGain = scale * D_FLT_002BE87C;
}
