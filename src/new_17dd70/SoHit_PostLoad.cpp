#include "sohit.h"
struct SO;
extern "C" void PostSoLoad(SO *pso);
extern "C" void SoHit_PostLoad(SOHIT *psohit)
{
    PostSoLoad(psohit);
    psohit->Slot83();
}
