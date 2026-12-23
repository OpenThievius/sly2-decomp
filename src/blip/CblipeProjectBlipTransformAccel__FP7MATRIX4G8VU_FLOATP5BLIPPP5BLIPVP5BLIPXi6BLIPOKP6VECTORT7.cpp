// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "blip.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "microprograms.h"
extern "C" float RadNormalize__Ff(float);
extern float g_2dded0;
extern "C" int CblipeProjectBlipTransformAccel__FP7MATRIX4G8VU_FLOATP5BLIPPP5BLIPVP5BLIPXi6BLIPOKP6VECTORT7(MATRIX4 *pmatDv, QW vecDt, VECTOR *ablipp, VECTOR *ablipv, BLIPROW *ablipx, int cblipe,
                                    int blipok, QW *pposMin, QW *pposMax)
{
    int cdead = 0;
    int iout = -1;
    LoadBlipFrame(*pmatDv, vecDt, *pposMax, *pposMin);
    float clock = g_2dded0;
    for (int iblipe = 0; iblipe < cblipe; iblipe++) {
        if (ablipv[iblipe].w <= clock) {
            cdead++;
            continue;
        }
        StartBlip(*(QW *)&ablipv[iblipe], *(QW *)&ablipp[iblipe]);
        iout++;
        *(QW *)&ablipx[iout] = *(QW *)&ablipx[iblipe];
        if (blipok == 2)
            ablipx[iout].spin = RadNormalize__Ff(ablipx[iblipe].spin + ablipx[iblipe].angle * LaneX(vecDt));
        WaitBlip();
        StoreBlip((QW *)&ablipv[iout], (QW *)&ablipp[iout]);
    }
    StoreBlipBounds(pposMax, pposMin);
    return cdead;
}
