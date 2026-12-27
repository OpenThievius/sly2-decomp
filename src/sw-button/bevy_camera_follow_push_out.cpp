// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "oxa.h"
#include "geom.h"
#include "sly2.h"
#include "alloc.h"
#include "vu0inline.h"
#include "vectorquad.h"

#define MAX_GEOMS_FOUND 0x100

extern "C" {
void *AllocateBackMemory(ALLOCREQ *);
void bevy_camera_follow_push_out(SW *psw, QW posA, QW posB, int (*pfnFilter)(void *, void *), void *pvContext, int *pcgeom, GEOM ***papgeom)
{
    VECTORQUAD box[2];
    ALLOCREQ req;
    QW lo = VectorMiniXyz(posA, posB);
    QW hi = VectorMaxXyz(posA, posB);
    int cgeom = 0;
    box[0].q = lo;
    box[1].q = hi;
    ALLOCREQ *preq = &req;
    req.cb = MAX_GEOMS_FOUND * sizeof(GEOM *);
    preq->cbAlign = 0x10;
    GEOM **apgeom = (GEOM **)AllocateBackMemory(preq);
    func_00133E30(psw);
    UpdateSwAaox__FP2SW(psw);
    for (OXA *poxa = (OXA *)psw->dlOxaWorld.head; poxa; poxa = (OXA *)poxa->dleWorld.next) {
        if (poxa->aMin[0] > box[1].v.x || poxa->aMax[0] < box[0].v.x || poxa->aMin[1] > box[1].v.y || poxa->aMax[1] < box[0].v.y || poxa->aMin[2] > box[1].v.z || poxa->aMax[2] < box[0].v.z)
            continue;
        for (GEOM *pgeom = (GEOM *)poxa->dlGeom.head; pgeom; pgeom = pgeom->pgeomNext) {
            if ((!pfnFilter || pfnFilter(pvContext, pgeom)) && cgeom < MAX_GEOMS_FOUND) {
                apgeom[cgeom++] = pgeom;
            }
        }
    }
    *papgeom = apgeom;
    *pcgeom = cgeom;
}
}
