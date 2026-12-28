#include "sohit.h"
extern "C" void func_001CB518(void *, void *);
extern "C" void func_0017F170(SOHIT *pso, void *pool)
{
    func_001CB518(pso, pool);
    pso->hp = pso->hpMax;
}
