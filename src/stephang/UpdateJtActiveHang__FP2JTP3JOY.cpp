// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "types.h"
#include "sly.h"
#include "joy.h"
#include "asega.h"
#include "clock.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ps2inline.h"

struct SMP;
struct ASEGBL : ASEG {};
extern "C" {
void GetJtHangHeading__FP2JTPf(SLY *, float *);
float RadNormalize__Ff(float);
void CalculateJtHangAccel__FP2JT(JT *);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
float GLimitAbs__Fff(float, float);
void SetStepRadTarget(JT *, float);
QW PosLoWorld(void *);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
float atan2f(float, float);
void SetJtState(JT *, int, int);
void func_001F5078(SO *);
int GrfbtnVjoyPressedWithin(JOY *, int, float);
void ClearVjoyPresses(JOY *, int);
void StartBinoc(void *, int, int, int);
void ReblendAsegbl(ASEGBL *);
extern QW g_2a2dc0;
extern SMP D_002BF570;
extern SMP D_002BF580;
extern float D_002BF554;
extern float D_002BF558;
extern float D_002BF55C;
extern float D_002BF560;
extern float D_002BF564;
extern float D_002BF568;
extern float D_002BF56C;
extern float D_002BF58C;
extern float D_002BF590;
}

static inline float GClamp(float g, float gMin, float gMax)
{
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

/* v scaled to unit length, or fallback when it is too short */
static inline QW NormalizeOr(QW v, QW fallback)
{
    QW length = SqrtX(SquaredLength(v));
    if (LaneX(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(v, length);
}

extern "C" void UpdateJtActiveHang__FP2JTP3JOY(SLY *psly, JOY *)
{
    VECTOR posJtcs; /* stored and never read, as in retail */
    VECTOR dirHang;
    VECTOR dirLocal;
    MATRIX3Q matLocal;
    float radHeading;
    int fForward = 0;
    int fBack = 0;

    GetJtHangHeading__FP2JTPf(psly, &radHeading);
    if (psly->fHangReverse != 0)
        radHeading = RadNormalize__Ff(radHeading + 3.1415927f);
    SetStepRadTarget(psly, radHeading);
    float radStick = RadNormalize__Ff(psly->pjoy->radStick - psly->radHeading);
    if (0.3f < psly->pjoy->uStick) {
        float radAbs = __builtin_fabsf(radStick);
        if (radAbs < 1.0471976f) {
            fForward = 1;
            psly->tHangStick = g_2dded0.t;
        } else if (2.0943952f < radAbs) {
            fBack = 1;
            psly->tHangStick = g_2dded0.t;
        }
    } else {
        psly->jthsStick = -1;
    }

    QW posHang = PosLoWorld(psly->ploJtcs);
    *(QW *)&posJtcs = posHang;
    *(QW *)&dirHang = NormalizeOr(VectorSub(posHang, PosLoWorld(psly)), g_2a2dc0);
    matLocal = LoadRotateMatrixRad(g_2a2dc0, psly->radHeading);
    *(QW *)&dirLocal = RowDots(matLocal.row[0], matLocal.row[1], matLocal.row[2], *(QW *)&dirHang);
    float radSwing = RadNormalize__Ff(atan2f(dirLocal.z, dirLocal.x) - 1.5707964f);

    int jths = psly->field_0x18D0;
    switch (jths) {
    case 0:
        if (fBack) {
            jths = 2;
        } else if (fForward) {
            if (D_002BF554 < g_2dded0.t - psly->field_0x18D4) {
                psly->jthsStick = 0;
                jths = 1;
            }
        } else if (D_002BF55C < g_2dded0.t - psly->tHangStick) {
            jths = 1;
        }
        break;
    case 2:
        if (fForward) {
            jths = 0;
        } else if (fBack) {
            if (D_002BF558 < g_2dded0.t - psly->field_0x18D4) {
                psly->jthsStick = jths;
                jths = 1;
            }
        } else if (D_002BF55C < g_2dded0.t - psly->tHangStick) {
            jths = 1;
        }
        break;
    case 1:
        if (fForward && psly->jthsStick != 0) {
            jths = 0;
            psly->jthsStick = -1;
        } else if (fBack && psly->jthsStick != 2) {
            jths = 2;
            psly->jthsStick = -1;
        } else if (__builtin_fabsf(radSwing) < D_002BF560) {
            // retail puts the comparison in a register and tests that; the two comparisons written in their ifs score 71
            int fSlow = LaneX(SqrtX(SquaredLength(psly->GetVelocityVec()))) < D_002BF568;
            if (fSlow)
                jths = 3;
        }
        break;
    case 3:
        if (fForward && psly->jthsStick != 0) {
            jths = 0;
            psly->jthsStick = -1;
        } else if (fBack && psly->jthsStick != 2) {
            jths = 2;
            psly->jthsStick = -1;
        } else {
            float radAbs = __builtin_fabsf(radSwing);
            if (D_002BF564 < radAbs) {
                // in a register in retail, as fSlow
                int fFast = D_002BF56C < LaneX(SqrtX(SquaredLength(psly->GetVelocityVec())));
                if (fFast)
                    jths = 1;
            }
        }
        break;
    }
    SetJtState(psly, 3, jths);

    CalculateJtHangAccel__FP2JT(psly);
    if (psly->phangbody != 0)
        func_001F5078(psly->phangbody->pso);
    if (GrfbtnVjoyPressedWithin(psly->pjoy, 0x400, 0.15f)) {
        if (psly->FCanUseGadget(3)) {
            ClearVjoyPresses(psly->pjoy, 0x400);
            StartBinoc(psly->PvBinoc(), 0, 0, 0);
        }
    }

    float uSwingGoal;
    float uForwardGoal;
    if (psly->field_0x18D0 == 3)
        return;
    switch (psly->field_0x18D0) {
    case 0:
        uForwardGoal = 1.0f;
        uSwingGoal = uForwardGoal;
        break;
    case 2:
        uSwingGoal = 1.0f;
        uForwardGoal = 0.0f;
        break;
    case 1:
        uSwingGoal = 0.0f;
        uForwardGoal = 0.5f < psly->uSwingForward ? 1.0f : 0.0f;
        break;
    }
    psly->uSwing = GSmooth__FfffP3SMPPf(psly->uSwing, uSwingGoal, g_2dded0.dt, &D_002BF570, 0);
    float uForward = GSmooth__FfffP3SMPPf(psly->uSwingForward, uForwardGoal, g_2dded0.dt, &D_002BF580, 0);
    float uSwing = psly->uSwing;
    psly->uSwingForward = uForward;
    psly->awSwing[0] = uSwing * uForward;
    psly->awSwing[3] = uSwing * (1.0f - uForward);
    psly->awSwing[6] = 1.0f - uSwing;
    ReblendAsegbl(psly->pasegblSwing);

    float uTurn = GClamp(radSwing / D_002BF58C, -1.0f, 1.0f);
    float tLocal = psly->pasegblSwing->tLength * (uTurn + 1.0f) * 0.5f;
    ((ASEGA *)psly->field_0x1030)->svtLocal = GLimitAbs__Fff((tLocal - ((ASEGA *)psly->field_0x1030)->tLocal) / g_2dded0.dt, D_002BF590);
}
