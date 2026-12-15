// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern CLOCK g_2dded0;
extern "C" {
extern QW D_002BD8F0, D_002BD900;
extern float D_002BD8D8, D_002BD8DC;
extern int B_003DD490;
void CStackFrame_Construct(void *);
void CStackFrame_Destructor(void *, int);
void func_0014F030();
void SvSquishCmEyeConstraint();
void bevy_camera_follow_push_out(void *, QW, QW, void *, void *, int *, void **);
QW SquishCmEye(void *, int, void *, void *, float, float, QW, QW);
}

extern "C" QW ClipCmEye(void *camera, QW eye, QW target)
{
    int frame;
    int count;
    void *items;
    VectorHolder frameTime = VectorHolderFromWord(*(u32 *)&g_2dded0.field_0x10);
    QW velocity = ScaleByReciprocalX(VectorSub(target, eye), frameTime.m_q);
    QW low = VectorAdd(eye, D_002BD8F0);
    QW high = VectorAdd(eye, D_002BD900);
    CStackFrame_Construct(&frame);
    bevy_camera_follow_push_out(&B_003DD490, low, high, (void *)func_0014F030, 0, &count, &items);
    float distance = LaneX(SqrtX(SquaredLength(velocity)));
    QW correction = SquishCmEye(camera, count, items, (void *)SvSquishCmEyeConstraint,
                                 D_002BD8D8, distance + D_002BD8DC, eye, velocity);
    VectorHolder resultTime = VectorHolderFromWord(*(u32 *)&g_2dded0.field_0x10);
    QW result = ScaleAddX(eye, correction, resultTime.m_q);
    CStackFrame_Destructor(&frame, 2);
    return result;
}
