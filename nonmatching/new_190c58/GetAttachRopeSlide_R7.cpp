// SPDX-License-Identifier: GPL-3.0-or-later
#include "attach.h"
#include "clock.h"
#include "crv.h"
#include "joy.h"
#include "ps2inline.h"
#include "slotso.h"
#include "vu0inline.h"

extern "C" {
extern const QW g_2a2dc0;
extern const QW g_2a2dd0;
extern f32 D_002BF668[2];
void EvaluateCrvFromU(CRV *, f32, QW *, QW *);
f32 SFromCrvU(CRV *, f32);
f32 SMaxCrv(CRV *);
f32 GSmooth__FfffP3SMPPf(f32, f32, f32, SMP *, f32 *);
QW SetVectorCylind__FP6VECTORfff(void *, f32, f32, f32);
}

extern "C" void GetAttachRopeSlide(ATTACH *pattach, CRV *pcrv, QW *pposOut, QW *pvelOut, f32 u)
{
    SMP smoothing;
    SMP *psmoothing = &smoothing;
    SLY *pjt = pattach->pjt;
    JOY *pjoy = pjt->pjoy;
    QW curvePosition;
    QW direction;
    EvaluateCrvFromU(pcrv, u, &curvePosition, &direction);

    direction = VectorSub(direction, VectorScaleX(g_2a2dc0, DotProduct(direction, g_2a2dc0)));
    QW tangentLength = SqrtX(SquaredLength(direction));
    f32 length = LaneX(tangentLength);
    QW zeroDirection = g_2a2dd0;
    if (length < 0.0001f)
        direction = zeroDirection;
    else
        direction = ScaleByReciprocalX(direction, tangentLength);

    QW cylinder = SetVectorCylind__FP6VECTORfff(pcrv, pjoy->radStick, 75.0f * pattach->field_0x2A0 * pjoy->uStick, 0.0f);
    f32 along = LaneX(DotProduct(cylinder, direction));

    f32 s = SFromCrvU(pcrv, u);
    smoothing.v.x = pattach->field_0x2A0;
    smoothing.v.y = pattach->field_0x260;
    smoothing.v.z = D_002BF668[0];
    f32 low;
    f32 high;
    GSmooth__FfffP3SMPPf(s, 50.0f, g_2dded0.dt, psmoothing, &low);
    GSmooth__FfffP3SMPPf(s, SMaxCrv(pcrv) - 50.0f, g_2dded0.dt, psmoothing, &high);
    *pposOut = VectorSub(curvePosition, pjt->posLocal);
    f32 scale = low;
    if (!(along < low)) {
        if (high < along)
            scale = high;
        else
            scale = along;
    }
    *pvelOut = VectorScaleX(direction, VectorFromFloat(scale));
}
