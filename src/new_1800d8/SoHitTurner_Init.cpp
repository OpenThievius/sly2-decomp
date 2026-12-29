#include "sohit.h"
extern "C" void SoHit_Init(SOHIT *pso);
extern "C" void SoHitTurner_Init(SOHIT *psohit)
{
    SoHit_Init(psohit);
    psohit->dhp = 10;
}
