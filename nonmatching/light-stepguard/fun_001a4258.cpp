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
    for (int i = 0; i < count; ++i) {
        float distance = LaneX(SqrtX(SquaredLength(VectorSub(point, spheres[i].pos))));
        if (distance < radius + spheres[i].radius)
            return 1;
    }
    for (int i = 1; i < count; ++i) {
        QW edge = VectorSub(spheres[i].pos, spheres[i - 1].pos);
        QW toPoint = VectorSub(point, spheres[i - 1].pos);
        QW length = SqrtX(SquaredLength(edge));
        QW cross = CrossProduct(toPoint, edge);
        QW edgeUnit = ScaleByReciprocalX(edge, length);
        QW perpendicular = CrossProduct(edgeUnit, cross);
        QW perpUnit = ScaleByReciprocalX(perpendicular, SqrtX(SquaredLength(perpendicular)));
        float slope = (spheres[i - 1].radius - spheres[i].radius) / LaneX(length);
        float side = Sqrt(1.0f - slope * slope);
        QW normal = BlendX(VectorFromFloat(slope), edgeUnit, VectorFromFloat(side), perpUnit);
        QW start = ScaleAddX(spheres[i - 1].pos, normal, VectorFromFloat(spheres[i - 1].radius));
        QW end = ScaleAddX(spheres[i].pos, normal, VectorFromFloat(spheres[i].radius));
        QW delta = VectorSub(point, start);
        QW segment = VectorSub(end, start);
        float height = LaneX(DotProduct(delta, normal));
        float t = LaneX(DotProduct(delta, segment)) / LaneX(SquaredLength(segment));
        if (height < radius && t >= 0.0f && t <= 1.0f)
            return 1;
    }
    return 0;
}
