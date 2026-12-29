#include "pzo_hide.h"
#include "smp.h"
extern float D_002BE870[3];
extern "C" void Chaser_SetTurnSmp(CHASER *pchaser, float scale)
{
    ((SMP *)pchaser->smp)->svFast = D_002BE870[0] * scale;
    ((SMP *)pchaser->smp)->svSlow = D_002BE870[1] * scale;
    ((SMP *)pchaser->smp)->dtFast = D_002BE870[2];
}
