// SPDX-License-Identifier: GPL-3.0-or-later
// FIntersectRayTriangle 0x11EBB0: Moller-Trumbore ray against triangle (vertex0, vertex1, vertex2). Returns 1 on a
// hit and stores the distance along the ray in *pt and the barycentric coordinates (u, v) in pbary[0], pbary[1].
#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"

extern "C" s32 FIntersectRayTriangle(QW direction, QW origin, QW vertex0, QW vertex1, QW vertex2, float *pt, float *pbary)
{
    VECTOR edge1, edge2, pvec, tvec, qvec;
    (*(QW *)&edge2) = VectorSub(vertex2, vertex0);
    (*(QW *)&pvec) = CrossProduct(direction, (*(QW *)&edge2));
    (*(QW *)&edge1) = VectorSub(vertex1, vertex0);
    float det = LaneX(DotProduct((*(QW *)&edge1), (*(QW *)&pvec)));
    if (-1e-6f < det && det < 1e-6f)
    {
        return 0;
    }
    float inverseDet = 1.0f / det;
    (*(QW *)&tvec) = VectorSub(origin, vertex0);
    float u = LaneX(DotProduct((*(QW *)&tvec), (*(QW *)&pvec))) * inverseDet;
    if (u < 0.0f || 1.0f < u)
    {
        return 0;
    }
    (*(QW *)&qvec) = CrossProduct((*(QW *)&tvec), (*(QW *)&edge1));
    float v = LaneX(DotProduct(direction, (*(QW *)&qvec))) * inverseDet;
    if (v < 0.0f || 1.0f < u + v)
    {
        return 0;
    }
    float t = LaneX(DotProduct((*(QW *)&edge2), (*(QW *)&qvec))) * inverseDet;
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
