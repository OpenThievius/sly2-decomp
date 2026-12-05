#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
struct Parms { char pad[0x50]; int kind; };
struct Hitfx { char pad[0x14]; Parms *parms; char pad2[8]; QW pos; char pad3[0x1C]; float tstart; int pad4; int state; };
extern "C" QW PosLoWorld(void *);

int NCompareHitfxForGuard(void *guard, Hitfx *a, Hitfx *b)
{
    int d = a->parms->kind - b->parms->kind;
    if (d != 0) return d;
    d = b->state - a->state;
    if (d != 0) return d;
    float ta = a->tstart;
    float tb = b->tstart;
    if (tb < ta) return -1;
    if (ta < tb) return 1;
    float da = LaneX(SquaredLength(VectorSub(VectorFromQuad(PosLoWorld(guard)), a->pos)));
    float db = LaneX(SquaredLength(VectorSub(VectorFromQuad(PosLoWorld(guard)), b->pos)));
    if (da < db) return -1;
    if (db > da) return 1;
    return (int)(((unsigned)a - (unsigned)b) * 0xAAAAAAABu) >> 5;
}
