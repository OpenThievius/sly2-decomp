// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "crv.h"

extern "C" {
void EvaluateBezierPos__FfffP6VECTORN63(float dtTotal, float dtElapsed, float timeScale, QW pos0, QW velocity0, QW pos1, QW velocity1, QW *pos, QW *velocity, QW *acceleration);

void FillCrvcCache(CRV *pcrv, int icv)
{
    if (icv != pcrv->field_0x148) {
        const QW *arow = pcrv->arowCurve;
        QW posStart = pcrv->apos[icv];
        QW posEnd = pcrv->apos[icv + 1];
        QW tangentOut = pcrv->field_0x144[icv];
        QW tangentIn = pcrv->field_0x140[icv + 1];
        QW rowY = arow[1];
        QW rowZ = arow[2];
        QW rowTranslation = arow[3];
        pcrv->mpisamps[0] = 0.0f;
        QW rowX = arow[0];
        QW posStartWorld = TransformPoint(posStart, rowX, rowY, rowZ, rowTranslation);
        QW posEndWorld = TransformPoint(posEnd, rowX, rowY, rowZ, rowTranslation);
        QW tangentOutWorld = TransformVector(tangentOut, rowX, rowY, rowZ);
        QW tangentInWorld = TransformVector(tangentIn, rowX, rowY, rowZ);
        float span = pcrv->au[icv + 1] - pcrv->au[icv];
        VECTOR previous;
        VECTOR current;
        for (int isamp = 0; isamp < CRV_SAMPLE_COUNT; isamp++) {
            float fraction = (float)isamp * (1.0f / CRV_SAMPLE_SPANS);
            EvaluateBezierPos__FfffP6VECTORN63(span, fraction * span, 1.0f, posStartWorld, tangentOutWorld, posEndWorld, tangentInWorld,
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
