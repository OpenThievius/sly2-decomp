// SPDX-License-Identifier: GPL-3.0-or-later
#include "bomb.h"
#include "oxa.h"
#include "geom.h"
extern "C" char B_003DD490[];
extern "C" void func_001F5990(void *);
extern "C" void PxpAdd(void *, void *, void *, QW, QW, float, int, void *, void *, void *);

extern "C" void AddBombCustomXps(BOMB *bomb, GEOM *other, int arg2, void *arg3, void *arg4, void *ppxpFirst)
{
    func_001F5990(bomb);
    if (bomb->fCustom == 0) return;
    BOMBXP *pxp = bomb->axp;
    for (; pxp < bomb->axp + bomb->cXp; pxp++) {
        if (pxp->pso == other->pso->poxa->owner) {
            PxpAdd(B_003DD490, bomb->ageom, other, pxp->pos, pxp->normal, pxp->dist, 9, 0, 0, ppxpFirst);
            return;
        }
    }
}
