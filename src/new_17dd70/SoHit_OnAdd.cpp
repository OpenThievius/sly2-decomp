#include "sohit.h"
extern "C" void SO_OnPoolClaim(SO *so, void *pool);
extern "C" void SoHit_OnAdd(SOHIT *pso, void *pool)
{
    SO_OnPoolClaim(pso, pool);
    pso->hp = pso->hpMax;
}
