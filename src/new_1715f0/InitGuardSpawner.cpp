#include "types.h"
#include "guardspawner.h"
struct LO;
extern "C" void InitLo(LO *);
extern "C" void InitGuardSpawner(GUARDSPAWNER *spawner) {
    InitLo((LO *)spawner);
    spawner->fCheckRadius = 1;
    spawner->sRadiusXy = 5500.0f;
    spawner->fCheckLine = 1;
    spawner->fCheckInner = 1;
    spawner->dtFree = 30.0f;
    spawner->dtReady = 50.0f;
}
