#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "hitfx.h"
extern "C" QW PosLoWorld(void *);

/* HITFX under its own name, so NCompareHitfxForGuard keeps its symbol */
struct Hitfx : HITFX {};

int NCompareHitfxForGuard(void *guard, Hitfx *a, Hitfx *b)
{
    int d = a->pdef->fSense - b->pdef->fSense;
    if (d != 0) return d;
    d = b->level - a->level;
    if (d != 0) return d;
    float ta = a->tStart;
    float tb = b->tStart;
    if (tb < ta) return -1;
    if (ta < tb) return 1;
    QW guardPosA = PosLoWorld(guard);
    float da = LaneX(SquaredLength(VectorSub(guardPosA, a->pos)));
    QW guardPosB = PosLoWorld(guard);
    float db = LaneX(SquaredLength(VectorSub(guardPosB, b->pos)));
    if (da < db) return -1;
    if (db > da) return 1;
    return (int)(((unsigned)a - (unsigned)b) * 0xAAAAAAABu) >> 5;
}
