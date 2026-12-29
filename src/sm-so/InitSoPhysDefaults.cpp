#include "phys.h"
#include "so.h"
extern "C" void InitSoPhysDefaults(SO *pso)
{
    float *gravity = pso->pphys->gravity;
    gravity[0] = 0.0f;
    gravity[2] = -1750.0f;
    gravity[1] = 0.0f;
    pso->pphys->ctForce = 3;
    pso->pphys->ctTorque = 3;
}
