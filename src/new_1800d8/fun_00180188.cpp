#include "sohit.h"
extern "C" void SoHit_Init(SOHIT *pso);
extern "C" void func_00180188(SOHIT *psohit)
{
    SoHit_Init(psohit);
    psohit->dhp = 10;
}
