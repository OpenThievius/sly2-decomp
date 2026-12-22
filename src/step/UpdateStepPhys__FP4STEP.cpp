// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
#include "geom.h"
#include "clock.h"
#include "vu0inline.h"

struct SMP;

extern "C" {
MATRIX4 InvertMatrix4Affine(const MATRIX4 *);
MATRIX4 __ml__FRC7MATRIX4T0(const MATRIX4 &, const MATRIX4 &);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
extern SMP D_002C3C68;
}

/* Moves the vertices of field_0x25C into the hull shape's space, and sets each hull vertex's velocity to what smooths it there over the frame */
void UpdateStepPhys(STEP *pstep)
{
    MATRIX4 mat;
    VECTOR pos;
    if (pstep->pgeomHull != 0 && pstep->field_0x25C != 0) {
        QW *pposSource = pstep->field_0x25C->shapeLocal.apos;
        QW *pposHull = pstep->pgeomHull->shapeLocal.apos;
        VECTOR *pvel = pstep->pgeomHull->plvo->avel;
        mat = __ml__FRC7MATRIX4T0(InvertMatrix4Affine(&pstep->pgeomHull->pxf->matWorld), pstep->field_0x25C->pxf->matWorld);
        int ipos = pstep->field_0x25C->cfixed;
        while (--ipos >= 0) {
            *(QW *)&pos = TransformPoint(*pposSource, *(QW *)&mat.row[0], *(QW *)&mat.row[1], *(QW *)&mat.row[2], *(QW *)&mat.row[3]);
            float *agPos = (float *)&pos;
            for (int ig = 0; ig < 3; ig++) {
                ((float *)pvel)[ig] = (GSmooth__FfffP3SMPPf(((float *)pposHull)[ig], agPos[ig], g_2dded0.dt, &D_002C3C68, 0) - ((float *)pposHull)[ig]) / g_2dded0.dt;
            }
            pposSource++;
            pposHull++;
            pvel++;
        }
    }
}
