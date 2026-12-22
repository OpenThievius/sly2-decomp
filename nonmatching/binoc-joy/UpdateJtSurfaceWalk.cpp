// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sly.h"
#include "joy.h"
#include "clock.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu.h"
#include "vu0inline.h"

struct SMP;
struct PLANELIST;

union WALKVECTOR { QW q; VECTOR v; };

/* the planes the surface's edges bound him with: func_001856B8 clears the count, func_001856C0 adds them */
struct PLANELIST {
    s32 cplane;
    u8 unknown_0x4[0xC];
    VECTOR aplane[8];
};

/* one entry of a plain blend: its weight, the animation and the velocity it moves at (BuildPlainBlend) */
struct BLENDENT {
    /* 0x00 */ f32 weight;
    /* 0x04 */ struct ASEG *paseg;
    u8 unknown_0x8[8];
    /* 0x10 */ QW vel;
};

/* the word of a blend this function reads */
struct BLENDVIEW {
    u8 unknown_0x0[0x78];
    /* 0x78 */ f32 speed;
};

extern "C" {
extern QW g_2a2dc0;
extern MATRIX3Q g_2ddfa0;
extern SMP D_002BE920;
extern SMP D_002BE930;
extern SMP D_002BE940;
QW PosLoWorld(void *);
MATRIX3Q *PmatLoWorld(void *);
void Spire_FindClosestPoint(LO *pspire, QW pos, s32 *pifaceStart, s32 *pifaceFound, QW *pposClosest, QW *pnormal);
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW vecY, QW vecZ);
void SmoothMatrix(MATRIX3Q *pmat, MATRIX3Q *pmatGoal, SMP *psmp, MATRIX3Q *pmatOut, QW *pangular, float dt);
QW PosSmooth(QW pos, QW posGoal, SMP *psmp, QW *pvelocity, float dt);
void func_001856B8(LO *pspire, PLANELIST *plist);
void func_001856C0(LO *pspire, PLANELIST *plist, int cpos, QW *aposCheck, SMP *psmp, float radius);
QW func_00185A80(LO *pspire, PLANELIST *plist, QW velocity);
void SetJtState(SLY *, int, int);
void SolvePlainBlendWeights(JT *, BLENDENT *, void *);
void __as__6VECTORG9VU_VECTOR(VECTOR *, QW);
}

/* v divided by its length, or fallback when the length is too small to divide by */
static inline QW DivideByLengthOr(QW v, QW magnitude, QW fallback)
{
    if (LaneX(magnitude) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(v, magnitude);
}

/* a float as the scale of a vector product */
static inline QW ScaleFromFloat(const float &value)
{
    VU_VALUE scale(VectorFromMemory(value)); // retail: lw rX,off(rX); qmtc2.ni rX
    return scale.m_q;
}

/* a vector of the given length along v, or along fallback when v is too short to have a direction */
static inline QW VectorOfLength(QW v, QW fallback, const float &length)
{
    QW magnitude = SqrtX(SquaredLength(v));
    QW scale = ScaleFromFloat(length);
    return VectorScaleX(DivideByLengthOr(v, magnitude, fallback), scale);
}

static inline QW Scale(QW v, VU_VALUE scale)
{
    return VectorScaleX(v, scale.m_q);
}

static inline void SetVector(VECTOR *pvec, float x, float y, float z)
{
    pvec->x = x;
    pvec->y = y;
    pvec->z = z;
}

static inline QW Rotate(QW v, const MATRIX3Q &mat)
{
    return TransformVector(v, mat.row[0], mat.row[1], mat.row[2]);
}

/* the point at `offset` in the frame `mat` at `pos` */
static inline void PosFromFrame(QW *pposOut, const QW *poffset, const MATRIX3Q &mat, const QW &pos)
{
    *pposOut = VectorAdd(pos, Rotate(*poffset, mat));
}

/* Sly walking on a surface of any slope: finds the plane under three points of his, turns and moves him smoothly onto it, sets the velocity
   the stick asks for in the camera's frame, holds it inside the surface's edges, then shows him standing or walking */
extern "C" void UpdateJtSurfaceWalk(SLY *psly)
{
    QW posSly = PosLoWorld(psly);
    WALKVECTOR posClosest;
    WALKVECTOR normalClosest;
    Spire_FindClosestPoint(psly->field_0x1F18, posSly, &psly->ifaceSurface, &psly->ifaceSurface, &posClosest.q, &normalClosest.q);
    MATRIX4 mat;
    QW aposHit[3];
    int ipos;
    QW posGoal;
    {
        QW toSurface = VectorSub(posClosest.q, posSly);
        QW up = DivideByLengthOr(toSurface, SqrtX(SquaredLength(toSurface)), VectorScaleX(normalClosest.q, VectorHolderFromFloat(-1.0f).m_q));
        posGoal = ScaleAddX(posClosest.q, up, VectorHolderFromFloat(-psly->aposSurfaceCheck[0].x).m_q);
        MATRIX3Q built = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(up, g_2a2dc0);
        MATRIX4 *pmat = &mat;
        __as__6VECTORG9VU_VECTOR((VECTOR *)&pmat->row[3], posGoal);
        *(MATRIX3Q *)pmat = built;
        mat.mat[2][3] = 0.0f;
        mat.mat[1][3] = 0.0f;
        mat.mat[0][3] = 0.0f;
        pmat->mat[3][3] = 1.0f;
    }
    for (ipos = 0; ipos < 3; ipos++)
        Spire_FindClosestPoint(psly->field_0x1F18, TransformPoint(*(QW *)&psly->aposSurfaceCheck[ipos], mat.row[0], mat.row[1], mat.row[2], mat.row[3]),
                               &psly->ifaceSurface, 0, &aposHit[ipos], 0);
    QW normal = CrossProduct(VectorSub(aposHit[2], aposHit[0]), VectorSub(aposHit[1], aposHit[0]));
    normal = ScaleByReciprocalX(normal, SqrtX(DotProduct(normal, normal)));
    psly->matHeading = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(normal, g_2a2dc0);
    WALKVECTOR angular;
    SmoothMatrix(PmatLoWorld(psly), &psly->matHeading, &D_002BE920, 0, &angular.q, g_2dded0.dt * 0.5f);
    psly->Slot36(angular.q);
    WALKVECTOR velocity;
    PosSmooth(posSly, posGoal, &D_002BE930, &velocity.q, g_2dded0.dt * 0.5f);
    PLANELIST planes;
    VECTOR aposCheck[3];
    for (ipos = 0; ipos < 3; ipos++)
        PosFromFrame((QW *)&aposCheck[ipos], (QW *)&psly->aposSurfaceCheck[ipos], psly->matHeading, posGoal);
    func_001856B8(psly->field_0x1F18, &planes);
    func_001856C0(psly->field_0x1F18, &planes, 3, (QW *)aposCheck, &D_002BE940, 10.0f);
    if (psly->pjoy->uStick > 0.0f) {
        WALKVECTOR stick;
        SetVector(&stick.v, 0.0f, -psly->pjoy->xLeft, psly->pjoy->yLeft);
        MATRIX3Q local;
        MATRIX3Q inverse;
        MATRIX3Q product;
        InvertMatrix3(&inverse, &psly->matHeading);
        local.row[0] = TransformVectorRowsFirst(g_2ddfa0.row[0], inverse.row[0], inverse.row[1], inverse.row[2]);
        local.row[1] = TransformVectorRowsFirst(g_2ddfa0.row[1], inverse.row[0], inverse.row[1], inverse.row[2]);
        local.row[2] = TransformVectorRowsFirst(g_2ddfa0.row[2], inverse.row[0], inverse.row[1], inverse.row[2]);
        product.row[0] = local.row[0];
        product.row[1] = local.row[1];
        product.row[2] = local.row[2];
        stick.q = Rotate(stick.q, product);
        stick.v.x = 0.0f;
        stick.q = VectorOfLength(stick.q, g_2a2dc0, psly->pjoy->uStick);
        psly->velGoal = BlendX(VectorHolderFromValue(stick.v.y).m_q, ((BLENDENT *)psly->blendC)[1].vel, VectorHolderFromValue(stick.v.z).m_q, ((BLENDENT *)psly->blendC)[2].vel);
        psly->velGoal = VectorScaleX(psly->velGoal, VectorHolderFromValue(((BLENDVIEW *)psly->field_0x1F10)->speed).m_q);
    } else {
        VECTOR *pvel = (VECTOR *)&psly->velGoal;
        pvel->x = pvel->y = pvel->z = 0.0f;
    }
    if (planes.cplane > 0) {
        QW minusOne = VectorHolderMoveFloat(-1.0f).m_q;
        QW velocityWorld = Rotate(Scale(psly->velGoal, VU_VALUE(minusOne)), psly->matHeading);
        QW velocityHeld = func_00185A80(psly->field_0x1F18, &planes, velocityWorld);
        MATRIX3Q inverse;
        InvertMatrix3(&inverse, &psly->matHeading);
        psly->velGoal = Rotate(Scale(velocityHeld, VU_VALUE(minusOne)), inverse);
    }
    int fWalking = LaneX(SquaredLength(psly->velGoal)) > 1.0f || psly->pjoy->uStick != 0.0f;
    if (fWalking) {
        SetJtState(psly, 0x15, 0xB);
        SolvePlainBlendWeights(psly, (BLENDENT *)psly->blendC, psly->field_0x1F10);
        psly->Slot35(VectorAdd(velocity.q, Rotate(VectorScaleX(psly->velGoal, VectorHolderFromFloat(-1.0f).m_q), psly->matHeading)));
    } else {
        SetJtState(psly, 0x15, 0xA);
        psly->Slot35(velocity.q);
    }
}
