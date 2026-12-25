// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "spire.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorops.h"

/* the closest triangle of a spire and the barycentric weights of its first two vertices */
struct SPIREHIT { int itri; float u; float v; };
union VU_SCALE { QW q; VECTOR v; };

extern "C" void FindClosestPointOnSegment(QW, QW, QW, QW *, float *, float *);

/* The point of a spire's surface closest to pos: every triangle in turn, projected onto its plane and, when the projection falls outside,
   onto the edge it is beyond. phit gets the triangle and its weights, ppos the point, pnormal the unit normal; each may be left out. */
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

    for (int itri = 0; itri < pspire->ctri; itri++) {
        int *aivert = ((int (*)[3])pspire->atri)[itri];
        VectorHolder a = TransformPointHolder(pspire->avert[aivert[0]], mat);
        VectorHolder b = TransformPointHolder(pspire->avert[aivert[1]], mat);
        VectorHolder c = TransformPointHolder(pspire->avert[aivert[2]], mat);
        VectorHolder vertexA = a;
        VectorHolder vertexB = b;
        VectorHolder vertexC = c;
        QW edge0 = VectorSub(a.m_q, c.m_q);
        QW edge1 = VectorSub(b.m_q, c.m_q);
        QW rel = VectorSub(pos, c.m_q);
        QW normal = CrossProduct(edge0, edge1);
        QW perp = CrossProduct(normal, edge1);
        QW q = CrossProduct(rel, edge0);
        float inverse = 1.0f / LaneX(DotProduct(edge0, perp));
        float u = inverse * LaneX(DotProduct(rel, perp));
        float v = inverse * LaneX(DotProduct(normal, q));
        if (u < 0.0f) {
            FindClosestPointOnSegment(pos, b.m_q, c.m_q, &point.q, &param.v.x, 0);
            hit.u = 0.0f;
            hit.v = 1.0f - param.v.x;
        } else if (v < 0.0f) {
            FindClosestPointOnSegment(pos, a.m_q, c.m_q, &point.q, &param.v.x, 0);
            hit.v = 0.0f;
            hit.u = 1.0f - param.v.x;
        } else if (u + v > 1.0f) {
            FindClosestPointOnSegment(pos, a.m_q, b.m_q, &point.q, &param.v.x, 0);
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
            point.q = BlendThreeX(scaleU, vertexA.m_q, scaleV, vertexB.m_q, scale.q, vertexC.m_q);
        }
        QW closest = point.q;
        float dist = LaneX(SquaredLength(VectorSub(closest, pos)));
        if (dist < distBest) {
            hit.itri = itri;
            distBest = dist;
            best = hit;
            bestPos = closest;
            bestNormal.q = normal;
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
