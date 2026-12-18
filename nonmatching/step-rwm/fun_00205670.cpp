#include "sly2.h"
#include "vu0inline.h"
#include "ps2inline.h"
struct RAYTRI {
    QW corner[3];
};
extern "C" {
void func_002057E8(void *, RAYTRI *);
s32 FIntersectRayTriangle(QW, QW, QW, QW, QW, float *, s32);
}
extern QW g_2a2dc0;
extern "C" s32 func_00205670(void *obj, QW origin, QW target, QW *hit)
{
    RAYTRI triangles[2];
    QW direction;
    VectorHolder scale;
    float distance;
    if (*(s32 *)((char *)obj + 0x208) == 0) {
        return 0;
    }
    func_002057E8(obj, triangles);
    QW offset = VectorSub(target, origin);
    QW length = SqrtX(SquaredLength(offset));
    float lengthValue = LaneX(length);
    if (lengthValue < 0.0001f) {
        direction = g_2a2dc0;
    } else {
        direction = ScaleByReciprocalX(offset, length);
    }
    for (QW *vertex = (QW *)triangles; vertex < &direction; vertex += 3) {
        s32 intersects = FIntersectRayTriangle(direction, origin, vertex[0], vertex[1], vertex[2], &distance, 0);
        if (distance <= lengthValue && (intersects & 1)) {
            scale = VectorHolderFromFloat(distance);
            *hit = VectorAdd(origin, VectorScaleX(direction, scale.m_q));
            return 1;
        }
    }
    return 0;
}
