// SPDX-License-Identifier: GPL-3.0-or-later
#include "bomb.h"
#include "oxa.h"
#include "geom.h"
struct SW;
extern "C" SW g_sw;
extern "C" void func_001F5990(struct SO *pso, struct GEOM *pgeom, int cbsp, void *absp, void *pbspLast, void *ptarget);
extern "C" void PxpAdd(SW *psw, GEOM *pgeomA, GEOM *pgeomB, QW pos, QW normal, float gScale, int kind, int nUser, int arg8, XP **ppxpHead);

extern "C" void AddBombCustomXps(BOMB *bomb, GEOM *other, int arg2, void *arg3, void *arg4, XP **ppxpFirst)
{
    func_001F5990(bomb, other, arg2, arg3, arg4, ppxpFirst);
    if (bomb->fCustom == 0) return;
    BOMBXP *pxp = bomb->axp;
    for (; pxp < bomb->axp + bomb->cXp; pxp++) {
        if (pxp->pso == other->pso->poxa->owner) {
            PxpAdd(&g_sw, bomb->ageom, other, pxp->pos, pxp->normal, pxp->dist, 9, 0, 0, ppxpFirst);
            return;
        }
    }
}
