// SPDX-License-Identifier: GPL-3.0-or-later
#include "alo.h"
#include "geom.h"
#include "bspzone.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" CBSP *PcgtPointInCbspQuick__FP4CBSPP6VECTOR(CBSP *, int, QW);

extern "C" int FPointInAloParts(ALO *alo, QW point)
{
    for (int i = 0; i < alo->cgeom; i++) {
        GEOM *geom = &alo->ageom[i];
        if (geom->grf & (1UL << 50))
            continue;
        if (geom->grf & (1UL << 49)) {
            int inSphere;
            QW delta = VectorSub(point, geom->pxf->matWorld.row[3]);
            float distanceSquared = LaneX(SquaredLength(delta));
            if (distanceSquared < geom->radius * geom->radius)
                inSphere = 1;
            else
                inSphere = 0;
            if (inSphere)
                return 1;
        }
        BSPC *bspc = (BSPC *)geom->field_0x68;
        if (bspc->pcbsp != 0 && PcgtPointInCbspQuick__FP4CBSPP6VECTOR(bspc->pcbsp, 0x7FFFFFFF, point))
            return 1;
    }
    return 0;
}
