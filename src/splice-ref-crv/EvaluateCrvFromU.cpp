// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "crv.h"
#include "vu0inline.h"

extern "C" {
int IcvFindCrvU(CRV *pcrv, float u, float *pdu, float *pduSeg);
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, QW *);
}

static inline QW Normalize(QW vector)
{
    return ScaleByReciprocalX(vector, SqrtX(DotProduct(vector, vector)));
}

/* the point at u between first (0) and second (1) */
static inline QW Lerp(float u, QW *aposSegment)
{
    QW scaleFirst = VectorHolderFromFloat(1.0f - u).m_q;
    QW first = aposSegment[0];
    QW scaleSecond = VectorHolderFromFloat(u).m_q;
    QW second = aposSegment[1];
    return BlendX(scaleFirst, first, scaleSecond, second);
}

/* the world position and the unit tangent of a curve at u: a segment of a line (crvk 0) or a Bezier segment. Either result may be left out */
extern "C" void EvaluateCrvFromU(CRV *pcrv, float u, QW *ppos, QW *pnormTangent)
{
    float du;
    float duSeg;
    int icv = IcvFindCrvU(pcrv, u, &du, &duSeg);
    MATRIX4 mat = *pcrv->PmatWorld();
    if (pcrv->crvk == 0) {
        if (ppos != 0) {
            QW pos = Lerp(du / duSeg, &pcrv->apos[icv]);
            *ppos = TransformPoint(pos, mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
        }
        if (pnormTangent != 0) {
            const QW &posEnd = pcrv->apos[icv + 1];
            QW tangent = VectorSub(posEnd, pcrv->apos[icv]);
            *pnormTangent = Normalize(TransformVector(tangent, mat.row[0], mat.row[1], mat.row[2]));
        }
    } else {
        EvaluateBezierPos__FfffP6VECTORN63(duSeg, du, 1.0f, pcrv->apos[icv], pcrv->field_0x144[icv], pcrv->apos[icv + 1], pcrv->field_0x140[icv + 1], ppos,
                                           pnormTangent, 0);
        if (ppos != 0)
            *ppos = TransformPoint(*ppos, mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
        if (pnormTangent != 0)
            *pnormTangent = Normalize(TransformVector(*pnormTangent, mat.row[0], mat.row[1], mat.row[2]));
    }
}
