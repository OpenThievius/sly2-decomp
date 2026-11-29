// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "ps2inline.h"
#include "vu0class.h"
struct SMP;
extern SMP D_002BD8E0;
extern float D_FLT_002BD8D8;
extern float B_FLT_002DDEE0;
extern "C" float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
extern "C" float SvSquishCmEyeConstraint(void *self, void *unused, QW point, QW *plane)
{
    float smoothed;
    GSmooth__FfffP3SMPPf(LaneXMoved(PlaneDistance(plane[1], plane[0])), *(float *)((char *)self + 0x48) - D_FLT_002BD8D8, B_FLT_002DDEE0, &D_002BD8E0, &smoothed);
    return LaneXMoved(DotProduct(point, plane[1])) - smoothed;
}
