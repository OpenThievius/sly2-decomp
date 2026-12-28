#include "pzo_hide.h"
extern "C" const float D_FLT_002BE87C;

extern "C" void Chaser_SetSpeedGain(CHASER *pchaser, float scale)
{
    pchaser->speedGain = scale * D_FLT_002BE87C;
}
