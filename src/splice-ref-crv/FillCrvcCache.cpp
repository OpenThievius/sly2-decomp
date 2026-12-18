// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "crv.h"

extern "C" {
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, void *);

void FillCrvcCache(CRV *pcrv, int icv)
{
    if (icv != pcrv->field_0x148) {
        MATRIX4 *pmat = (MATRIX4 *)((char *)pcrv + 0x100);
        QW pointA = pcrv->apos[icv];
        QW pointB = pcrv->apos[icv + 1];
        QW tangentOut = pcrv->field_0x144[icv];
        QW tangentIn = pcrv->field_0x140[icv + 1];
        QW rowB = pmat->row[1];
        QW rowC = pmat->row[2];
        QW rowD = pmat->row[3];
        pcrv->mpisamps[0] = 0.0f;
        QW rowA = pmat->row[0];
        QW worldA = TransformPoint(pointA, rowA, rowB, rowC, rowD);
        QW worldB = TransformPoint(pointB, rowA, rowB, rowC, rowD);
        QW rotatedOut = TransformVector(tangentOut, rowA, rowB, rowC);
        QW rotatedIn = TransformVector(tangentIn, rowA, rowB, rowC);
        float span = pcrv->au[icv + 1] - pcrv->au[icv];
        VECTOR previous;
        VECTOR current;
        for (int isamp = 0; isamp < 11; isamp++) {
            float fraction = (float)isamp * 0.1f;
            EvaluateBezierPos__FfffP6VECTORN63(span, fraction * span, 1.0f, worldA, rotatedOut, worldB, rotatedIn,
                                               (QW *)&current, 0, 0);
            if (isamp > 0) {
                QW difference = VectorSub(*(QW *)&previous, *(QW *)&current);
                pcrv->mpisamps[isamp] = pcrv->mpisamps[isamp - 1] + LaneX(SqrtX(SquaredLength(difference)));
            }
            *(QW *)&previous = *(QW *)&current;
        }
        pcrv->field_0x148 = icv;
    }
}
}
