// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" int IcvFindCrvU(CRV *, float, float *, float *);
extern "C" void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, QW *);

extern "C" void EvaluateCrvFromU(CRV *pcrv, QW *ppos, QW *ptangent, float u)
{
    float du;
    float duSeg;
    QW tangent;
    int icv = IcvFindCrvU(pcrv, u, &du, &duSeg);
    MATRIX4 matWorld = *pcrv->PmatWorld();

    if (pcrv->crvk == 0) {
        if (ppos != 0) {
            float t = du / duSeg;
            VectorHolder scale = VectorHolderFromFloat(t);
            QW firstScale = scale.m_q;
            scale = VectorHolderFromFloat(1.0f - t);
            QW point = BlendX(firstScale, pcrv->apos[icv + 1], scale.m_q, pcrv->apos[icv]);
            *ppos = TransformPoint(point, matWorld.row[0], matWorld.row[1], matWorld.row[2], matWorld.row[3]);
        }
        if (ptangent != 0) {
            tangent = VectorSub(pcrv->apos[icv + 1], pcrv->apos[icv]);
            tangent = TransformVector(tangent, matWorld.row[0], matWorld.row[1], matWorld.row[2]);
        }
    } else {
        EvaluateBezierPos__FfffP6VECTORN63(duSeg, du, 1.0f, pcrv->apos[icv], pcrv->field_0x144[icv], pcrv->apos[icv + 1], pcrv->field_0x140[icv + 1], ppos, ptangent, 0);
        if (ppos != 0)
            *ppos = TransformPoint(*ppos, matWorld.row[0], matWorld.row[1], matWorld.row[2], matWorld.row[3]);
        if (ptangent != 0)
            tangent = TransformVector(*ptangent, matWorld.row[0], matWorld.row[1], matWorld.row[2]);
    }
    if (ptangent != 0) {
        QW length = SqrtX(SquaredLength(tangent));
        QW divisor = VectorFromFloat(1.0f + LaneX(length));
        *ptangent = ScaleByReciprocalX(tangent, divisor);
    }
}
