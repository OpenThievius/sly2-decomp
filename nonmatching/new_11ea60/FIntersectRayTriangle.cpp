// SPDX-License-Identifier: GPL-3.0-or-later
// FIntersectRayTriangle 0x11EBB0: Moller-Trumbore ray against triangle (vertex0, vertex1, vertex2). Returns 1 on a
// hit and stores the distance along the ray in *pt and the barycentric coordinates (u, v) in pbary[0], pbary[1].
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" s32 FIntersectRayTriangle(QW direction, QW origin, QW vertex0, QW vertex1, QW vertex2, float *pt, float *pbary)
{
    QW edge1[1], edge2[1], pvec[1], tvec[1], qvec[1];
    edge2[0] = VectorSub(vertex2, vertex0);
    pvec[0] = CrossProduct(direction, edge2[0]);
    float det = LaneX(DotProduct(edge1[0], pvec[0]));
    edge1[0] = VectorSub(vertex1, vertex0);
    if (-1e-6f < det && det < 1e-6f)
    {
        return 0;
    }
    float inverseDet = 1.0f / det;
    tvec[0] = VectorSub(origin, vertex0);
    float u = LaneX(DotProduct(tvec[0], pvec[0])) * inverseDet;
    if (u < 0.0f || 1.0f < u)
    {
        return 0;
    }
    qvec[0] = CrossProduct(tvec[0], edge1[0]);
    float v = LaneX(DotProduct(direction, qvec[0])) * inverseDet;
    if (v < 0.0f || 1.0f < u + v)
    {
        return 0;
    }
    float t = LaneX(DotProduct(edge2[0], qvec[0])) * inverseDet;
    if (t < 0.0f)
    {
        return 0;
    }
    if (pt != 0)
    {
        *pt = t;
    }
    if (pbary != 0)
    {
        pbary[0] = u;
        pbary[1] = v;
    }
    return 1;
}
