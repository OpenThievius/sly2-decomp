// SPDX-License-Identifier: GPL-3.0-or-later
#include "lsg.h"
#include "ps2inline.h"
#include "vu0inline.h"
extern "C" {
extern QW g_2a2da0;
void InitPlaneFromNormalPos(void *, QW, QW);
}
extern "C" int ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(QW center, float radius, QW a, QW b, int count, LSG *out)
{
    if (count <= 0)
        return 0;
    QW offset = VectorSub(a, center);
    float cc = LaneXMoved(SquaredLength(offset)) - radius * radius;
    QW edge = VectorSub(b, a);
    float bb = 2.0f * LaneXMoved(DotProduct(edge, offset));
    float aa = LaneXMoved(SquaredLength(edge));
    float disc = bb * bb - (aa * cc) * 4.0f;
    if (disc < 0.0001f)
        return 0;
    float root = Sqrt(disc);
    float first = (-bb - root) / (2.0f * aa);
    float last = (-bb + root) / (2.0f * aa);
    if ((first < 0 && last < 0) || (first > 1 && last > 1))
        return 0;
    if (first < 0)
        first = 0;
    if (last > 1)
        last = 1;
    float range[2] = {first, last};
    for (int i = 0; i < 2; i++) {
        float t = range[i];
        out->as[i] = t;
        QW pos = BlendX(VectorFromFloat(1.0f - t), b, VectorFromFloat(t), a);
        out->apos[i] = pos;
        QW normal = VectorSub(pos, center);
        QW length = SqrtX(SquaredLength(normal));
        if (LaneXMoved(length) < 0.0001f)
            normal = g_2a2da0;
        else
            normal = ScaleByReciprocalX(normal, length);
        InitPlaneFromNormalPos(&out->anormal[i], normal, pos);
    }
    out->unk48 = 1;
    return 1;
}
