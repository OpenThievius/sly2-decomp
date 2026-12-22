// SPDX-License-Identifier: GPL-3.0-or-later
#include "ps2inline.h"
#include "vu0inline.h"
#include "sly2.h"
#include "crv.h"
#include "matrix3q.h"

struct CONSTR;
extern "C" {
int IcvFindCrvU(CRV *pcrv, float u, float *pdu, float *pduSeg);
float SFromCrvU(CRV *pcrv, float u);
QW ApplyConstr(CONSTR *pconstr, QW vec);
}

static inline QW TransformPosition(const MATRIX4 *pmat, QW pos)
{
    return TransformPoint(pos, pmat->row[0], pmat->row[1], pmat->row[2], pmat->row[3]);
}

/* scales the vector to length 1, returns the length it had */
static inline float NormalizeVector(QW *pvector)
{
    VECTOR original;
    *(QW *)&original = *pvector;
    QW length = SqrtX(DotProduct(*pvector, *pvector));
    *pvector = ScaleByReciprocalX(*pvector, length);
    return LaneXMoved(length);
}

/* the point of a line curve nearest to pos, walking from the segment that holds u to a neighbour while the projection falls past an end */
extern "C" void FindCrvlClosestPointFromU(CRV *pcrv, QW pos, float u, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps)
{
    VECTOR segment;
    MATRIX4 mat;
    float du;
    float duSeg;
    int fBackward = 0;
    int fForward = 0;
    int icvLast;
    int icv = IcvFindCrvU(pcrv, u, &du, &duSeg);
    mat = *pcrv->PmatWorld();
    for (;;) {
        const MATRIX3Q *prot = (const MATRIX3Q *)&mat; /* the matrix without its position */
        QW direction = TransformVector(VectorSub(pcrv->apos[icv + 1], pcrv->apos[icv]), prot->row[0], prot->row[1], prot->row[2]);
        QW posStart = TransformPosition(&mat, pcrv->apos[icv]);
        QW offset = VectorSubByReference(pos, posStart);
        *(QW *)&segment = direction;
        if (pconstr != 0) {
            offset = ApplyConstr(pconstr, offset);
            *(QW *)&segment = ApplyConstr(pconstr, *(QW *)&segment);
        }
        float length = NormalizeVector((QW *)&segment);
        float s = LaneXMoved(DotProduct(*(QW *)&segment, offset));
        u = 0.0f;
        if (s < 0.0f) {
            if (fForward) {
                u = 1.0f;
                icv = icvLast;
                break;
            }
            if (icv > 0)
                icv--;
            else if (pcrv->closed)
                icv = pcrv->ccv - 2;
            else
                break;
            fBackward = 1;
            icvLast = icv;
        } else if (length < s) {
            if (fBackward) {
                icv = icvLast;
                break;
            }
            if (icv < pcrv->ccv - 2) {
                icv++;
            } else if (pcrv->closed) {
                icv = 0;
            } else {
                u = 1.0f;
                break;
            }
            fForward = 1;
            icvLast = icv;
        } else {
            u = s / length;
            break;
        }
    }
    if (pposClosest != 0) {
        QW scaleStart = VectorHolderFromFloat(1.0f - u).m_q;
        QW posStart = pcrv->apos[icv];
        QW scaleEnd = VectorHolderFromFloat(u).m_q;
        QW posEnd = pcrv->apos[icv + 1];
        *pposClosest = TransformPosition(&mat, BlendX(scaleStart, posStart, scaleEnd, posEnd));
    }
    if (pnormTangentClosest != 0) {
        const MATRIX3Q *prot = (const MATRIX3Q *)&mat; /* the matrix without its position */
        const QW &posEnd = pcrv->apos[icv + 1];
        QW tangent = TransformVector(VectorSub(posEnd, pcrv->apos[icv]), prot->row[0], prot->row[1], prot->row[2]);
        *pnormTangentClosest = ScaleByReciprocalX(tangent, SqrtX(DotProduct(tangent, tangent)));
    }
    u = (1.0f - u) * pcrv->au[icv] + u * pcrv->au[icv + 1];
    if (pu != 0)
        *pu = u;
    if (ps != 0)
        *ps = SFromCrvU(pcrv, u);
}
