// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jt.h"
#include "joy.h"
#include "xf.h"
#include "phys.h"
#include "clock.h"
#include "matrix3q.h"
#include "pzo_hide.h"
#include "ps2inline.h"
#include "vu0class.h"

struct SMP;

/* a glide target: an object of the list at B_003E13E4 */
struct GLIDETARGET : LO {
    u8 unknown_0x50[0x108];
    /* 0x158 */ f32 dzTop;
    u8 unknown_0x15C[0x18];
    /* 0x174 */ GLIDETARGET *pglideNext;
    u8 unknown_0x178[0x4];
    /* 0x17C */ s32 fDisabled;
};

/* an object of the list at B_003E1420 */
struct LANDTARGET : LO {
    u8 unknown_0x50[0x90];
    /* 0xE0 */ LANDTARGET *plandNext;
    u8 unknown_0xE4[0x4];
    /* 0xE8 */ f32 radiusLand;
};

/* the blended animation the glide drives: only the pointer to its weights is read here */
struct GLIDEBLEND { u8 unknown_0x0[0x114]; f32 *pg; };

/* what JMP + 0x16C points at: its state is read */
struct JMPPOWER { u8 unknown_0x0[0x134]; s32 state; };

/* the JMP fields (include/jmp.h) this function reads, with the ones that header does not name yet */
struct JMPSTEER {
    /* 0x00 */ JT *pjt;
    /* 0x04 */ s32 field_0x4;
    /* 0x08 */ s32 direction;
    /* 0x0C */ LO *ploTarget;
    /* 0x10 */ f32 uTarget;
    /* 0x14 */ f32 sTarget;
    u8 unknown_0x18[0x4];
    /* 0x1C */ s32 state;
    u8 unknown_0x20[0x4];
    /* 0x24 */ s32 fTapped;
    u8 unknown_0x28[0x10];
    /* 0x38 */ f32 gWish;
    /* 0x3C */ f32 zMax;
    /* 0x40 */ s32 stick;
    /* 0x44 */ f32 tStick;
    /* 0x48 */ f32 tStickPush;
    /* 0x4C */ f32 tStickRelease;
    u8 unknown_0x50[0x50];
    /* 0xA0 */ QW velWish;
    /* 0xB0 */ f32 radLaunch;
    /* 0xB4 */ f32 uBlend;
    /* 0xB8 */ f32 gWishMax;
    u8 unknown_0xBC[0xA4];
    /* 0x160 */ LO *ploRide;
    /* 0x164 */ f32 uRide;
    u8 unknown_0x168[0x4];
    /* 0x16C */ JMPPOWER *ppower;
    /* 0x170 */ s32 field_0x170;
    /* 0x174 */ s32 field_0x174;
    u8 unknown_0x178[0x4];
    /* 0x17C */ f32 uIdle;
    u8 unknown_0x180[0x8];
    /* 0x188 */ f32 uLeft;
    u8 unknown_0x18C[0x8];
    /* 0x194 */ f32 uRight;
    u8 unknown_0x198[0x8];
    /* 0x1A0 */ f32 uForward;
    u8 unknown_0x1A4[0x8];
    /* 0x1AC */ f32 uBack;
    u8 unknown_0x1B0[0x8];
    /* 0x1B8 */ void *pasegbl;
    /* 0x1BC */ GLIDEBLEND *pblendGlide;
    /* 0x1C0 */ f32 dxGlide;
    /* 0x1C4 */ f32 dzGlide;
};

union VU_QUAD { QW q; VECTOR v; };

extern "C" {
extern GLIDETARGET *B_003E13E4;
extern LANDTARGET *B_003E1420;
extern JT *g_2e1e40;
extern QW g_2a2da0;
extern QW g_2a2dc0;
extern QW g_2a2dd0;
extern QW D_002BF890;
extern float D_FLT_002BF730;
extern float D_002BF734;
extern float D_FLT_002BF780[];
extern LM D_002BF798;
extern float D_002BF834;
extern float D_002BF838;
extern float D_002BF83C;
extern float D_002BF840;
extern float D_002BF844;
extern float D_002BF848;
extern LM D_002BF850;
extern LM D_002BF858;
extern SMP D_002BF860;
extern LM D_002BF870;
extern float D_002BF878;
extern float D_002BF87C;
extern float D_002BF880;
extern float D_002BF8A0;
QW PosLoWorld(LO *);
void MeasureJtJumpToTarget__FP2JTP6VECTORP3ALOT1T1PfT5T1T1(JMPSTEER *, QW, LO *, QW, QW, float *, float *, QW *, QW *);
void ClosestPointOnSegment(QW, QW, QW, QW *, float *, float *);
QW VelocityXfAtPos(XF *, int, QW);
QW ConvertXfPos(int, XF *, QW);
QW ConvertXfVec(int, XF *, QW);
void PredictXfTransform(XF *, XF *, float, MATRIX4 *, MATRIX4 *);
void EvaluateBezierPos__FfffP6VECTORN63(float, float, float, QW, QW, QW, QW, QW *, QW *, QW *);
void SetJmpBodyState(JMPSTEER *, int, void *);
float RadYawSo(SO *);
float RadNormalize__Ff(float);
void CalculateSinCos__FfPfT1(float, float *, float *);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
void ReblendAsegbl(void *);
void EvaluateCrvFromU(void *, float, QW *, QW *);
void func_001CC2E8(void *);
void SetStepRadTargetDir(STEP *, QW);
void DrainJtPower(JT *, float);
QW SetVectorCylind__FP6VECTORfff(float, float, float);
float atan2f(float, float);
float cosf(float);
MATRIX3Q BuildRotateVectorsMatrix(QW, QW);
MATRIX3Q LoadRotateMatrixRad(QW, float);
void SetStepRadTarget(STEP *, float);
float SProjectVector__FP6VECTORT0(QW, QW, QW *, QW *);
QW LimitVectorLength__FP6VECTORfT0(QW, float);
void func_00140C88(JT *, int);
void bevy_player_p18_gadget_glide_steer(JMPSTEER *);
}

#ifdef __mips__
static inline float GMin(float a, float b) { return a <? b; }
#else
static inline float GMin(float a, float b) { return a < b ? a : b; } /* host: GCC 2.95 has no <? on clang */
#endif

static inline float GLimit(float g, float gMin, float gMax)
{
    if (g < gMin)
        return gMin;
    if (g > gMax)
        return gMax;
    return g;
}

/* the blend of a range's two ends */
static inline float GLerpLm(LM *plm, float u)
{
    return (1.0f - u) * plm->gMin + u * plm->gMax;
}

/* vec moves faster than the threshold in the xy plane */
static inline bool FMovingXy(QW vec)
{
    return LaneX(SqrtX(SquaredLengthXy(vec))) > D_002BF848;
}

/* a float in lane x of a quadword that has a stack home */
static inline QW ScaleFromFloat(float g)
{
    VU_QUAD scale;
    scale.q = VectorFromFloat(g);
    return scale.q;
}

/* the part of vec perpendicular to the unit vector normal */
static inline QW VectorReject(QW vec, QW normal)
{
    return VectorSub(vec, VectorScaleX(normal, DotProduct(vec, normal)));
}

/* the rows of matRight turned by matLeft */
static inline MATRIX3Q MultiplyRotations(const MATRIX3Q &matLeft, const MATRIX3Q &matRight)
{
    MATRIX3Q result;
    result.row[0] = TransformVectorRowsFirst(matRight.row[0], matLeft.row[0], matLeft.row[1], matLeft.row[2]);
    result.row[1] = TransformVectorRowsFirst(matRight.row[1], matLeft.row[0], matLeft.row[1], matLeft.row[2]);
    result.row[2] = TransformVectorRowsFirst(matRight.row[2], matLeft.row[0], matLeft.row[1], matLeft.row[2]);
    return result;
}

/* makes *pvec a unit vector, or *pvecDefault when it is too short; returns its length */
static inline float NormalizeVector(QW *pvec, const QW *pvecDefault)
{
    QW vec = *pvec;
    QW length = SqrtX(DotProduct(vec, vec));
    if (LaneXMoved(length) < 0.0001f)
        *pvec = *pvecDefault;
    else
        *pvec = ScaleByReciprocalX(vec, length);
    return LaneXMoved(length);
}

void bevy_player_p18_gadget_glide_steer(JMPSTEER *pjmp)
{
    VU_QUAD posJt;
    VU_QUAD velJt;
    VU_QUAD posTarget;
    float dt, score, uSegment, sSegment, uSegmentLand, sSegmentLand, radTargetYaw;
    JOY *pjoy = pjmp->pjt->pjoy;
    MEMBER *pmember;

    switch (pjmp->stick) {
    case 0:
        if (pjoy->uStick > 0.9f) {
            pjmp->stick = 1;
            pjmp->tStickPush = g_2dded0.t;
        } else if (g_2dded0.t - pjmp->tStick > D_002BF834) {
            pjmp->fTapped = 1;
        }
        break;
    case 1:
        if (pjoy->uStick < 0.9f) {
            pjmp->stick = 2;
            pjmp->tStickRelease = g_2dded0.t;
            if (g_2dded0.t - pjmp->tStickPush < D_002BF838)
                pjmp->fTapped = 1;
        }
        break;
    case 3:
        if (pjoy->uStick > 0.2f)
            pjmp->fTapped = 1;
        break;
    }

    posJt.q = PosLoWorld(pjmp->pjt);
    velJt.q = pjmp->pjt->GetVelocityVec();

    switch (pjmp->state) {
    case 0: case 2: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
    case 18: case 19: case 20: case 21: case 22:
        break;
    default: {
        GLIDETARGET *pglideBest = 0;
        LANDTARGET *plandBest = 0;
        float scoreBest = 1500.0f;
        float dtBest;
        VU_QUAD posBest;
        VU_QUAD velTarget;
        VU_QUAD velBest;
        for (GLIDETARGET *pglide = B_003E13E4; pglide; pglide = pglide->pglideNext) {
            if (pglide->fDisabled)
                continue;
            QW pos = PosLoWorld(pglide);
            if (LaneX(SquaredLengthXy(VectorSub(pos, posJt.q))) > 360000.0f)
                continue;
            if (LaneZInGeneralRegister(pos) + pglide->dzTop < posJt.v.z)
                continue;
            MeasureJtJumpToTarget__FP2JTP6VECTORP3ALOT1T1PfT5T1T1(pjmp, velJt.q, pglide, VectorSub(pos, pjmp->pjt->posLocal), g_2a2dd0,
                                                                 &dt, &score, &posTarget.q, &velTarget.q);
            if (score > scoreBest)
                continue;
            VU_QUAD posStart;
            VU_QUAD velRelative;
            VU_QUAD posEnd;
            posStart.q = VectorSub(posJt.q, pos);
            QW velCur = velJt.q;
            velRelative.q = VectorSub(velCur, pglide->GetVelocityVec());
            posEnd.q = ScaleAddX(posStart.q, velRelative.q, VectorHolderFromFloat(GMin(0.25f, dt)).m_q);
            posEnd.v.z = posStart.v.z = 0.0f;
            ClosestPointOnSegment(g_2a2dd0, posStart.q, posEnd.q, 0, &uSegment, &sSegment);
            if (sSegment > D_002BF83C || uSegment == 0.0f) {
                if (sSegment > D_002BF83C * 0.25f)
                    continue;
                if (velJt.v.z > 0.0f)
                    continue;
            }
            pglideBest = pglide;
            plandBest = 0;
            posBest = posTarget;
            velBest = velTarget;
            dtBest = dt;
            scoreBest = score;
        }

        for (LANDTARGET *pland = B_003E1420; pland; pland = pland->plandNext) {
            VU_QUAD pos;
            pos.q = PosLoWorld(pland);
            if (LaneX(SquaredLengthXy(VectorSub(posJt.q, pos.q))) > D_002BF840 * D_002BF840)
                continue;
            MeasureJtJumpToTarget__FP2JTP6VECTORP3ALOT1T1PfT5T1T1(pjmp, velJt.q, pland, VectorSub(pos.q, pjmp->pjt->posLocal), g_2a2dd0,
                                                                 &dt, &score, &posTarget.q, &velTarget.q);
            if (score > scoreBest)
                continue;
            VU_QUAD velLand;
            VU_QUAD posStart;
            VU_QUAD velRelative;
            VU_QUAD posEnd;
            velLand.q = VelocityXfAtPos((XF *)pland->Slot32(0), 0, pos.q);
            posStart.q = VectorSub(posJt.q, pos.q);
            velRelative.q = VectorSub(velJt.q, velLand.q);
            posEnd.q = ScaleAddX(posStart.q, velRelative.q, VectorHolderFromFloat(GMin(0.25f, dt)).m_q);
            posEnd.v.z = posStart.v.z = 0.0f;
            ClosestPointOnSegment(g_2a2dd0, posStart.q, posEnd.q, 0, &uSegmentLand, &sSegmentLand);
            if (sSegmentLand > pland->radiusLand || uSegmentLand == 0.0f) {
                if (sSegmentLand > pland->radiusLand * 0.25f)
                    continue;
                if (velJt.v.z > 0.0f)
                    continue;
            }
            plandBest = pland;
            pglideBest = 0;
            posBest = posTarget;
            velBest = velTarget;
            dtBest = dt;
            scoreBest = score;
        }

        if (pglideBest || plandBest) {
            XF *pxf = pjmp->pjt->pxfLinear;
            pxf->tArrive = g_2dded0.t + dtBest;
            pxf->posGoal = ConvertXfPos(0, pxf->pxfParent, posBest.q);
            pxf->velGoal = ConvertXfVec(0, pxf->pxfParent,
                                        VectorHolderFromFloats3(velBest.v.x, velBest.v.y, velJt.v.z + dtBest * pjmp->pjt->pphys->gravity[2]).m_q);
            if (pglideBest)
                SetJmpBodyState(pjmp, 6, pglideBest);
            else
                SetJmpBodyState(pjmp, 8, plandBest);
        }
        break;
    }
    }

    radTargetYaw = pjmp->pjt->radHeading;
    switch (pjmp->state) {
    case 6: case 8:
        posTarget.q = VectorSub(PosLoWorld(pjmp->ploTarget), pjmp->pjt->posLocal);
    predict: {
        MATRIX4 matPredicted;
        MATRIX4 matVelocity;
        LO *ploTarget = pjmp->ploTarget;
        XF *pxf = pjmp->pjt->pxfLinear;
        float dtArrive = pxf->tArrive - g_2dded0.t;
        XF *pxfTarget = (XF *)ploTarget->Slot32(0);
        PredictXfTransform(pxfTarget, 0, dtArrive, &matPredicted, &matVelocity);
        QW posLocal = ConvertXfPos(0, pxfTarget, posTarget.q);
        pxf->posGoal = ConvertXfPos(0, pxf->pxfParent, TransformPoint(posLocal, matPredicted.row[0], matPredicted.row[1], matPredicted.row[2], matPredicted.row[3]));
        if (pjmp->state != 10) {
            VU_QUAD velArrive;
            velArrive.q = TransformPoint(posLocal, matVelocity.row[0], matVelocity.row[1], matVelocity.row[2], matVelocity.row[3]);
            velArrive.v.z = velJt.v.z + dtArrive * pjmp->pjt->pphys->gravity[2];
            pxf->velGoal = ConvertXfVec(0, pxf->pxfParent, velArrive.q);
        }
        break;
    }
    case 10: case 11: {
        pmember = 0;
        if (pjmp->ploTarget)
            pmember = &((ATTACHCRV *)pjmp->ploTarget)->member;
    find:
        pmember->GetPosFromParam(pjmp->pjt, &posTarget, &radTargetYaw, pjmp->sTarget);
        goto predict;
    }
    case 9: {
        pmember = 0;
        if (pjmp->ploTarget)
            pmember = &((ATTACHCYL *)pjmp->ploTarget)->member;
        goto find;
    }
    case 12: {
        pmember = 0;
        if (pjmp->ploTarget)
            pmember = &((ATTACHCYL *)pjmp->ploTarget)->member;
        goto find;
    }
    case 13: {
        pmember = 0;
        if (pjmp->ploTarget)
            pmember = &((ATTACHCYL *)pjmp->ploTarget)->member;
        goto find;
    }
    case 18:
        posTarget.q = PosLoWorld(pjmp->ploTarget);
        goto predict;
    }

    switch (pjmp->state) {
    case 6: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 18: {
        VU_QUAD velStart;
        VU_QUAD velEnd;
        XF *pxf = pjmp->pjt->pxfLinear;
        float dtArrive = pxf->tArrive - g_2dded0.t + g_2dded0.dt;
        EvaluateBezierPos__FfffP6VECTORN63(dtArrive, 0.0f, 1.0f, pxf->mat.row[3], pxf->vel, pxf->posGoal, pxf->velGoal, 0, 0, &velStart.q);
        EvaluateBezierPos__FfffP6VECTORN63(dtArrive, dtArrive, 1.0f, pxf->mat.row[3], pxf->vel, pxf->posGoal, pxf->velGoal, 0, 0, &velEnd.q);
        float svSum = LaneX(SqrtX(DotProduct(velStart.q, velStart.q))) + LaneX(SqrtX(DotProduct(velEnd.q, velEnd.q)));
        float dtHalf = dtArrive * 0.5f;
        if (svSum * dtHalf > D_002BF844)
            SetJmpBodyState(pjmp, 4, 0);
        break;
    }
    }

    float radOffset = D_FLT_002BF780[pjmp->direction];
    float radTarget = pjmp->pjt->radHeading;
    switch (pjmp->state) {
    case 0:
        if (pjoy->uStick > 0.2f)
            radTarget = pjoy->radStick + radOffset;
        break;
    case 11: case 12: case 13:
        radTarget = radTargetYaw;
        break;
    case 17: case 19:
        break;
    case 20: {
        float sinStick, cosStick;
        float radYaw = RadYawSo(pjmp->pjt);
        CalculateSinCos__FfPfT1(RadNormalize__Ff(pjoy->radStick - radYaw), &sinStick, &cosStick);
        float forward = cosStick * pjoy->uStick;
        float side = sinStick * pjoy->uStick;
        float uBlend = (forward + 1.0f) * 0.5f;
        if (pjmp->pblendGlide) {
            float *pg = pjmp->pblendGlide->pg;
            pg[1] = GSmooth__FfffP3SMPPf(pg[1], GLerpLm(&D_002BF798, uBlend), g_2dded0.dt, &D_002BF860, 0);
        }
        radTarget = radYaw + GLerpLm(&D_002BF870, uBlend) * side * g_2dded0.dt;
        pjmp->dxGlide = GLerpLm(&D_002BF850, uBlend);
        pjmp->dzGlide = GLerpLm(&D_002BF858, uBlend);
        pjmp->uIdle = 1.0f - pjoy->uStick;
        if (pjoy->uStick != 0.0f) {
            float scale = pjoy->uStick / (__builtin_fabsf(side) + __builtin_fabsf(forward));
            if (side < 0.0f) {
                pjmp->uLeft = 0.0f;
                pjmp->uRight = -side * scale;
            } else {
                pjmp->uRight = 0.0f;
                pjmp->uLeft = side * scale;
            }
            if (forward > 0.0f) {
                pjmp->uBack = 0.0f;
                pjmp->uForward = forward * scale;
            } else {
                pjmp->uForward = 0.0f;
                pjmp->uBack = -forward * scale;
            }
        } else {
            pjmp->uLeft = 0.0f;
            pjmp->uRight = 0.0f;
            pjmp->uForward = 0.0f;
            pjmp->uBack = 0.0f;
        }
        ReblendAsegbl(pjmp->pasegbl);
        break;
    }
    case 14: case 15: {
        VU_QUAD posLook;
        if (pjmp->state == 15)
            EvaluateCrvFromU(pjmp->ploTarget, pjmp->uTarget, &posLook.q, 0);
        else
            posLook.q = PosLoWorld(pjmp->ploTarget);
        if (pjmp->pjt != g_2e1e40)
            func_001CC2E8((char *)pjmp->pjt + 0x900);
        SetStepRadTargetDir(pjmp->pjt, VectorSub(posLook.q, posJt.q));
        radTarget = pjmp->pjt->radHeading;
        break;
    }
    case 22: {
        DrainJtPower(pjmp->pjt, D_002BF878);
        JT *pjtGoal = pjmp->pjt;
        pjtGoal->velGoal = SetVectorCylind__FP6VECTORfff(pjoy->radStick + 3.1415927f, pjoy->uStick * D_002BF87C, D_002BF880);
        if (FMovingXy(velJt.q))
            pjmp->pjt->radHeading = atan2f(velJt.v.y, velJt.v.x) + radOffset;
        MATRIX3Q matTilt;
        {
            QW scaleVelocity = ScaleFromFloat(0.5f);
            QW scaleGoal = ScaleFromFloat(-0.5f);
            QW up = g_2a2dc0;
            QW velFlat = VectorReject(velJt.q, up);
            QW goalFlat = VectorReject(pjmp->pjt->velGoal, up);
            QW normal = ScaleAddTwoX(D_002BF890, velFlat, scaleVelocity, goalFlat, scaleGoal);
            matTilt = BuildRotateVectorsMatrix(up, normal);
        }
        JT *pjtSpring = pjmp->pjt;
        pjtSpring->matHeading = TransformRows3(LoadRotateMatrixRad(g_2a2dc0, pjtSpring->radHeading), matTilt);
        break;
    }
    default:
        if (pjmp->pjt->Slot92())
            radTarget = pjmp->pjt->radHeading;
        else if (FMovingXy(velJt.q))
            radTarget = atan2f(velJt.v.y, velJt.v.x) + radOffset;
        break;
    }
    if (pjmp->state != 22)
        SetStepRadTarget(pjmp->pjt, radTarget);

    switch (pjmp->state) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 7: {
        float gWish;
        switch (pjmp->state) {
        case 2: case 3:
            gWish = D_002BF734;
            break;
        case 5: {
            if (pjoy->uStick > 0.2f)
                pjmp->uBlend = GLimit(cosf(pjoy->radStick - pjmp->radLaunch), 0.0f, pjmp->uBlend);
            float gLaunch = D_FLT_002BF730;
            gWish = pjmp->gWishMax > gLaunch ? (1.0f - pjmp->uBlend) * gLaunch + pjmp->uBlend * pjmp->gWishMax : gLaunch;
            break;
        }
        default:
            gWish = D_FLT_002BF730;
            break;
        }
        gWish *= pjmp->gWish;
        VU_QUAD velWish;
        velWish.q = SetVectorCylind__FP6VECTORfff(pjoy->radStick, pjoy->uStick * gWish, 0.0f);
        JT *pjtWish = pjmp->pjt;
        QW *prow = pjtWish->matHeading.row;
        pjtWish->velGoal = VectorScaleX(RowDots(prow[0], prow[1], prow[2], velWish.q), VectorHolderFromFloat(-1.0f).m_q);
        if ((pjmp->state != 0 || pjmp->stick == 3) && !pjmp->fTapped) {
            VU_QUAD velocity;
            VU_QUAD velSide;
            velocity.q = pjmp->pjt->GetVelocityVec();
            velocity.v.z = 0.0f;
            float speed = NormalizeVector(&velocity.q, &g_2a2da0);
            float sProject = SProjectVector__FP6VECTORT0(velWish.q, velocity.q, 0, &velSide.q);
            if (sProject < speed && sProject > speed * -0.25f) {
                velWish.q = ScaleAddX(velSide.q, velocity.q, VectorHolderFromFloat(speed).m_q);
                velWish.q = LimitVectorLength__FP6VECTORfT0(velWish.q, gWish);
            }
        }
        if (pjmp->ploRide) {
            QW velCur = velWish.q;
            VectorHolder scale = VectorHolderLoadWord((u32 *)&pjmp->uRide);
            velWish.q = ScaleAddXScaleFirst(velCur, pjmp->ploRide->GetVelocityVec(), scale.m_q);
        }
        pjmp->velWish = velWish.q;
        break;
    }
    }

    if (posJt.v.z > pjmp->zMax)
        pjmp->zMax = posJt.v.z;
    if (pjmp->field_0x174 && pjmp->ppower && pjmp->field_0x170 && pjmp->ppower->state == 1 && velJt.v.z < D_002BF8A0)
        func_00140C88(pjmp->pjt, pjmp->field_0x170);
}
