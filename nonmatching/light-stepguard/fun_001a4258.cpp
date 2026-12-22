/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct PATHSPHERE {
    QW pos;
    float radius;
    u8 unknown_0x14[0xC];
};
extern "C" int func_001A4258(QW point, int count, const PATHSPHERE *spheres, float radius)
{
    int i;
    float distance;
    for (i = 0; i < count; ++i) {
        distance = LaneX(SqrtX(SquaredLength(VectorSub(VectorFromQuad(point), spheres[i].pos))));
        if (distance < radius + spheres[i].radius)
            return 1;
    }
    for (i = 1; i < count; ++i) {
        QW toPoint = VectorSub(VectorFromQuad(point), spheres[i - 1].pos);
        QW edge = VectorSub(spheres[i].pos, spheres[i - 1].pos);
        float length = LaneXInGeneralRegister(SqrtX(DotProduct(edge, edge)));
        QW cross = CrossProduct(toPoint, edge);
        QW edgeUnit = ScaleByReciprocalX(edge, VectorHolderFromFloat(length).m_q);
        QW perpendicular = CrossProduct(edgeUnit, cross);
        QW perpUnit = ScaleByReciprocalX(perpendicular, SqrtX(SquaredLength(perpendicular)));
        float slope = (spheres[i - 1].radius - spheres[i].radius) / length;
        float side = Sqrt(1.0f - slope * slope);
        QW normal = BlendX(VectorHolderFromFloat(slope).m_q, edgeUnit, VectorHolderFromFloat(side).m_q, perpUnit);
        QW start = ScaleAddX(spheres[i - 1].pos, normal, VectorHolderFromFloat(spheres[i - 1].radius).m_q);
        QW end = ScaleAddX(spheres[i].pos, normal, VectorHolderFromFloat(spheres[i].radius).m_q);
        QW delta = VectorSub(VectorFromQuad(point), start);
        QW segment = VectorSub(end, start);
        float t = LaneXMoved(DotProduct(delta, segment)) / LaneXMoved(SquaredLength(segment));
        distance = LaneX(DotProduct(delta, normal));
        if (distance < radius && t >= 0.0f && t <= 1.0f)
            return 1;
    }
    return 0;
}
