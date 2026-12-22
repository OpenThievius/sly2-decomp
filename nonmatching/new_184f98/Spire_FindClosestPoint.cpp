// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "spire.h"
#include "ps2inline.h"
#include "vu0inline.h"

/* the closest triangle of a spire and the barycentric weights of its first two vertices */
struct SPIREHIT { int itri; float u; float v; };
union VU_SCALE { QW q; VECTOR v; };

extern "C" void ClosestPointOnSegment(QW, QW, QW, QW *, float *, float *);

extern "C" void Spire_FindClosestPoint(SPIRE *pspire, QW pos, int, SPIREHIT *phit, QW *ppos, QW *pnormal)
{
    MATRIX4 mat = *((LO *)pspire)->PmatWorld();
    SPIREHIT hit;
    SPIREHIT best;
    VU_SCALE point;
    VU_SCALE scale;
    VU_SCALE param;
    VU_SCALE bestNormal;
    QW bestPos;
    float distBest = 3.402823466e+38f;
    int found = 0;

    for (int itri = 0; itri < pspire->ctri; itri++) {
        int *aivert = ((int (*)[3])pspire->atri)[itri];
        QW p0 = TransformPoint(pspire->avert[aivert[0]], mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
        QW p1 = TransformPoint(pspire->avert[aivert[1]], mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
        QW p2 = TransformPoint(pspire->avert[aivert[2]], mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
        QW a = VectorCopy(p0);
        QW c = VectorCopy(p2);
        QW b = VectorCopy(p1);
        QW edge0 = VectorSub(a, c);
        QW edge1 = VectorSub(b, c);
        QW rel = VectorSubByReference(pos, c);
        QW normal = CrossProduct(edge0, edge1);
        QW perp = CrossProduct(normal, edge1);
        QW q = CrossProduct(rel, edge0);
        float inverse = 1.0f / LaneX(DotProduct(edge0, perp));
        float u = inverse * LaneX(DotProduct(rel, perp));
        float v = inverse * LaneX(DotProduct(normal, q));
        if (u < 0.0f) {
            ClosestPointOnSegment(pos, b, c, &point.q, &param.v.x, 0);
            hit.u = 0.0f;
            hit.v = 1.0f - param.v.x;
        } else if (v < 0.0f) {
            ClosestPointOnSegment(pos, a, c, &point.q, &param.v.x, 0);
            hit.v = 0.0f;
            hit.u = 1.0f - param.v.x;
        } else if (u + v > 1.0f) {
            ClosestPointOnSegment(pos, a, b, &point.q, &param.v.x, 0);
            hit.v = param.v.x;
            hit.u = 1.0f - param.v.x;
        } else {
            hit.u = u;
            hit.v = v;
            scale.q = VectorFromFloat(u);
            QW scaleU = scale.q;
            scale.q = VectorFromFloat(v);
            QW scaleV = scale.q;
            scale.q = VectorFromFloat(1.0f - u - v);
            point.q = BlendThreeX(scaleU, p0, scaleV, p1, scale.q, p2);
        }
        QW closest = point.q;
        float dist = LaneX(SquaredLength(VectorSub(closest, pos)));
        if (dist < distBest) {
            hit.itri = itri;
            distBest = dist;
            best = hit;
            bestPos = closest;
            bestNormal.q = normal;
            found = 1;
        }
    }
    if (phit != 0)
        *phit = best;
    if (ppos != 0)
        *ppos = bestPos;
    QW normalBest = bestNormal.q;
    if (pnormal != 0)
        *pnormal = ScaleByReciprocalX(normalBest, SqrtX(SquaredLength(normalBest)));
}
