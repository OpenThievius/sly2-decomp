// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly2.h"
#include "crv.h"

struct CONSTR;
extern "C" {
QW ApplyConstr(CONSTR *pconstr, QW vec);
float SFromCrvU(CRV *pcrv, float u);
void FindCrvClosestPointFromU(struct CRV *pcrv, QW pos, float u, struct CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
}

#define FLT_MAX 3.4028235e38f

static inline QW TransformPosition(const MATRIX4 *pmat, QW pos)
{
    return TransformPoint(pos, pmat->row[0], pmat->row[1], pmat->row[2], pmat->row[3]);
}

static inline float LimitFloat(float value, float minimum, float maximum)
{
    if (value < minimum)
        value = minimum;
    else if (maximum < value)
        value = maximum;
    return value;
}

/* the point of the whole curve nearest to pos: every segment of a line curve, or the nearest control point of another curve refined from its u */
extern "C" void FindCrvClosestPointAll(CRV *pcrv, QW pos, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps)
{
    MATRIX4 mat;
    const MATRIX4 *pmatWorld = pcrv->PmatWorld();
    mat.row[0] = pmatWorld->row[0];
    mat.row[1] = pmatWorld->row[1];
    mat.row[2] = pmatWorld->row[2];
    mat.row[3] = pmatWorld->row[3];
    switch (pcrv->crvk) {
    case 0: {
        float distanceBest = FLT_MAX;
        float uBest = -1.0f;
        QW posPrevious = TransformPosition(&mat, pcrv->apos[0]);
        for (int icv = 1; icv < pcrv->ccv; icv++) {
            QW offset = VectorSub(pos, posPrevious);
            QW posCurrent = TransformPosition(&mat, pcrv->apos[icv]);
            QW segment = VectorSub(posCurrent, posPrevious);
            if (pconstr != 0) {
                segment = ApplyConstr(pconstr, segment);
                offset = ApplyConstr(pconstr, offset);
            }
            float t = LimitFloat(LaneXMoved(DotProductSharingOnes(offset, segment)) / LaneXMoved(DotProductSharingOnes(segment, segment)), 0.0f, 1.0f);
            VECTOR posOn;
            QW scalePrevious = VectorHolderFromFloat(1.0f - t).m_q;
            QW scaleCurrent = VectorHolderFromFloat(t).m_q;
            *(QW *)&posOn = BlendX(scalePrevious, posPrevious, scaleCurrent, posCurrent);
            QW offsetOn = VectorSubByReference(pos, *(QW *)&posOn);
            if (pconstr != 0)
                offsetOn = ApplyConstr(pconstr, offsetOn);
            float distance = LaneXMoved(SqrtX(DotProductSharingOnes(offsetOn, offsetOn)));
            if (distance < distanceBest) {
                distanceBest = distance;
                uBest = (1.0f - t) * pcrv->au[icv - 1] + t * pcrv->au[icv];
                if (pposClosest != 0)
                    *pposClosest = *(QW *)&posOn;
                if (pnormTangentClosest != 0) {
                    QW tangent = VectorSub(posCurrent, posPrevious);
                    *pnormTangentClosest = ScaleByReciprocalX(tangent, SqrtX(DotProductSharingOnes(tangent, tangent)));
                }
            }
            posPrevious = posCurrent;
        }
        if (pu != 0)
            *pu = uBest;
        if (ps != 0)
            *ps = SFromCrvU(pcrv, uBest);
        break;
    }
    case 1: {
        float distanceBest = FLT_MAX;
        int icvBest = -1;
        for (int icv = 0; icv < pcrv->ccv; icv++) {
            QW offset = VectorSub(pos, TransformPosition(&mat, pcrv->apos[icv]));
            if (pconstr != 0)
                offset = ApplyConstr(pconstr, offset);
            float distance = LaneXMoved(SqrtX(DotProductSharingOnes(offset, offset)));
            if (distance < distanceBest) {
                distanceBest = distance;
                icvBest = icv;
            }
        }
        FindCrvClosestPointFromU(pcrv, pos, pcrv->au[icvBest], pconstr, pposClosest, pnormTangentClosest, pu, ps);
        break;
    }
    }
}
