#include "types.h"
struct HITFX;
struct HITFXDEF;
struct LO;
extern "C" void PhitfxSpawn_156548(HITFXDEF *, QW, LO *, HITFX **);
extern "C" HITFX *PhitfxSpawn(HITFXDEF *pdef, QW pos, LO *ploTarget)
{
    HITFX *phitfx;
    PhitfxSpawn_156548(pdef, pos, ploTarget, &phitfx);
    return phitfx;
}
