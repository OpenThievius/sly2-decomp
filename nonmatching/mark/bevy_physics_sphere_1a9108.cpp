// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "lsg.h"
#include "ps2inline.h"
#include "vu0inline.h"
struct BSPFACE {
    QW plane;
    u64 field_0x10;
    s32 flags;
};
struct BSP {
    BSP *negative;
    BSP *positive;
    BSPFACE *face;
};
struct SPHERECONTACT {
    QW pos;
    QW plane;
    s32 kind;
};
extern "C" {
void CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void *PvAllocStackImpl__Fi(ALLOCREQ *);
int PruneBsp__FP3BSPP6VECTORfPP3BSP(BSP *, BSP *, QW, float, int *, BSP **);
int ClsgClipEdgeToBsp(BSP *, int, QW, QW, int, LSG *);
void InitPlaneFromNormalPos(void *, QW, QW);
}
extern "C" void bevy_physics_sphere_1a9108(BSP *tree, BSP *end, float radius, QW pos, SPHERECONTACT *hit)
{
    char frame[16];
    LSG segments[16];
    radius = radius > 100.0f ? radius : 100.0f;
    CStackFrame_Construct(frame);
    ALLOCREQ request;
    request.cb = 0xFFFC;
    request.cbAlign = 0x10;
    BSP *pool = (BSP *)PvAllocStackImpl__Fi(&request);
    while (radius < 52000.0f) {
        int left = 0x1555;
        BSP *next = pool;
        int result = PruneBsp__FP3BSPP6VECTORfPP3BSP(tree, end, pos, radius, &left, &next);
        if (result == 2) {
            int count = next - pool;
            float best = 0;
            for (int i = 0; i < count; ++i) {
                BSPFACE *face = pool[i].face;
                if (face->flags & 0x1000)
                    continue;
                face->flags |= 0x1000;
                QW outside = ScaleAddX(pos, face->plane, VectorFromFloat(radius + 1.0f));
                if (ClsgClipEdgeToBsp(next - 1, 0x7FFFFFFF, outside, pos, 16, segments) > 0) {
                    if (best < segments[0].as[0]) {
                        best = segments[0].as[0];
                        QW normal = VectorSub(outside, pos);
                        normal = ScaleByReciprocalX(normal, SqrtX(SquaredLength(normal)));
                        hit->pos = segments[0].apos[0];
                        InitPlaneFromNormalPos(&hit->plane, normal, hit->pos);
                        hit->kind = 0xC;
                    }
                }
            }
            for (int i = 0; i < count; ++i)
                pool[i].face->flags &= ~0x1000;
            if (best > 0) {
                CStackFrame_Destructor(frame, 2);
                return;
            }
        }
        radius *= 2.0f;
    }
    CStackFrame_Destructor(frame, 2);
}
