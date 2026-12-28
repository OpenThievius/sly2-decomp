#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "hitfx.h"
struct LO;
extern "C" s128 PosLoWorld(LO *plo);

/* HITFX under its own name, so NCompareHitfxForGuard keeps its symbol */
struct Hitfx : HITFX {};

extern "C" int NCompareHitfxForGuard(void *guard, Hitfx *a, Hitfx *b)
{
    int difference = a->pdef->fSense - b->pdef->fSense;
    if (difference != 0) return difference;
    difference = b->level - a->level;
    if (difference != 0) return difference;
    float tStartA = a->tStart;
    float tStartB = b->tStart;
    if (tStartB < tStartA) return -1;
    if (tStartA < tStartB) return 1;
    QW guardPosA = PosLoWorld((LO *)guard);
    float sqDistanceA = LaneX(SquaredLength(VectorSub(guardPosA, a->pos)));
    QW guardPosB = PosLoWorld((LO *)guard);
    float sqDistanceB = LaneX(SquaredLength(VectorSub(guardPosB, b->pos)));
    if (sqDistanceA < sqDistanceB) return -1;
    if (sqDistanceB > sqDistanceA) return 1;
    return a - b;
}
