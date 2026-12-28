#include "types.h"
#include "guardspawner.h"
struct Lo;
void InitLo(Lo *); /* the symbol this calls names the type Lo */
extern "C" void InitGuardSpawner(GUARDSPAWNER *spawner) {
    InitLo((Lo *)spawner);
    spawner->fCheckRadius = 1;
    spawner->sRadiusXy = 5500.0f;
    spawner->fCheckLine = 1;
    spawner->fCheckInner = 1;
    spawner->dtFree = 30.0f;
    spawner->dtReady = 50.0f;
}
