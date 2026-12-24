// SPDX-License-Identifier: GPL-3.0-or-later
#include "carrythrow.h"
#include "bentley.h"
#include "clock.h"
#include "clq.h"
#include "geom.h"
#include "goals.h"
#include "lsg.h"
#include "matrix3q.h"
#include "oxa.h"
#include "phys.h"
#include "sw.h"
#include "vu0inline.h"
#include "vectorops.h"
#include "ps2inline.h"

extern "C" {
QW ConvertAloPos(void *, void *, QW);
QW PosLoWorld(void *);
QW FCalculateMuzzleVelocity__FP6VECTORT0fT0P2SO(QW, QW, float, QW);
int FGadgetAcquired(int);
void bevy_camera_follow_push_out(void *, QW, QW, void *, void *, int *, int *);
int func_0021FB18(OXA *, GEOM *);
int PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, int, LSG *);
int CSolveQuadratic__FfffPf(float, float, float, float *);
MATRIX3Q BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(QW, QW);
void func_0021C5F8(void *, QW);
void *__as__6VECTORG9VU_VECTOR(void *, QW);
float atan2f(float, float);
float RadYawSo(void *);
float RadNormalize__Ff(float);
void ReblendAsegbl(void *);
extern float D_002C40E4;
extern CLQ D_002C40F0;
extern float D_002C4100;
extern float D_002C4104;
extern QW g_2a2dc0;
}
extern SW B_003DD490;
/* the allocator stack's frame: what PvAllocStack takes in its scope is released when it is destroyed */
class CStackFrame {
public:
    CStackFrame();
    ~CStackFrame();
    void *m_pvPrev;
};

/* CARRYTHROW with the word that follows the fields carrythrow.h declares */
struct CARRYTHROWARC : CARRYTHROW {
    /* 0x130 */ f32 tArc; /* the time the shown arc ends */
};

/* one point of the displayed arc (0x50 bytes) */
struct ARCPOINT {
    /* 0x00 */ f32 t;
    /* 0x04 */ f32 fVisible;
    /* 0x08 */ s32 field_0x8;
    u8 unknown_0xC[0x4];
    /* 0x10 */ MATRIX4 mat;
};

/* the object that shows the arc (CARRYTHROW::ploDisplay) */
struct ARCDISPLAY {
    u8 unknown_0x0[0x158];
    /* 0x158 */ s32 cpoint;
    /* 0x15C */ ARCPOINT *apoint;
};

static inline float GMax(float a, float b)
{
    return a >? b;
}

static inline float GClamp(float g, float lo, float hi)
{
    if (g < lo)
        return lo;
    if (hi < g)
        return hi;
    return g;
}

static inline float EvaluateClq(const CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

/* the distance between two points */
static inline float SDistance(QW posA, QW posB)
{
    return LaneX(Length(DifferenceHolder(posA, posB)).m_q);
}

/* the position at time t of a throw from pos */
static inline QW PosBallistic(const QW &pos, const QW &gravity, const QW &velocity, float t)
{
    float tHalf = t * 0.5f;
    return ScaleAddTwoX(pos, velocity, VectorHolderFromFloat(t).m_q, gravity, VectorHolderFromFloat(t * tHalf).m_q);
}

/* Recomputes the throw's arc: the launch velocity that reaches the aim point, the time it hits something (kept within a rate of change), the
   points shown up to there, and the weights of the aim and throw blends */
extern "C" void CarryThrow_UpdateArc(CARRYTHROWARC *pcarry, int fLimitRate)
{
    QW posLaunch = ConvertAloPos(pcarry->pjtOwner, 0, pcarry->vecLaunch.q);
    QW posAim = pcarry->cameraAnchor.q;
    QW gravity = pcarry->pso->pphys->dvGravity;
    float uDistance = GClamp((LaneX(SqrtX(SquaredLengthXy(VectorSub(posAim, PosLoWorld(pcarry->pjtOwner))))) - pcarry->field_0x1C) / (pcarry->field_0x20 - pcarry->field_0x1C), 0.0f, 1.0f);
    QW velocity = FCalculateMuzzleVelocity__FP6VECTORT0fT0P2SO(posLaunch, pcarry->cameraAnchor.q, EvaluateClq(&D_002C40F0, uDistance), gravity);
    float zVelocity = LaneZInGeneralRegister(velocity);
    QW posApex = PosBallistic(posLaunch, gravity, velocity, GMax(-zVelocity / LaneZInGeneralRegister(gravity), 0.0f));
    float dtArc = FGadgetAcquired(0x24) ? D_002C40E4 * pcarry->field_0x24 : pcarry->field_0x24;
    QW posEnd = PosBallistic(posLaunch, gravity, velocity, dtArc);
    CStackFrame frame;
    int cpso;
    int papso;
    QW posMin = VectorMiniXyz(posApex, posEnd);
    QW posMax = VectorMaxXyz(posApex, posEnd);
    bevy_camera_follow_push_out(&B_003DD490, VectorMiniXyz(posLaunch, posMin), VectorMaxXyz(posLaunch, posMax), (void *)func_0021FB18, pcarry->pso->poxa, &cpso, &papso);
    pcarry->velocity = velocity;

    VECTOR aposArc[30];
    float dtStep = dtArc * (1.0f / 29.0f);
    float t;
    QW posPrev = posLaunch;
    int ipos;
    for (ipos = 1; (u32)ipos < 29; ipos++) {
        t = (float)ipos * dtStep;
        QW pos = PosBallistic(posLaunch, gravity, velocity, t);
        LSG lsg;
        if (PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(1, posPrev, pos, cpso, papso, &lsg)) {
            float at[2];
            int ct = CSolveQuadratic__FfffPf(LaneZInGeneralRegister(gravity) * 0.5f, LaneZInGeneralRegister(velocity), LaneZInGeneralRegister(posLaunch) - ((VECTOR *)&lsg.apos[0])->z, at);
            float tHit = 0.0f;
            float sHit = 3.402823466e+38f;
            for (int it = 0; it < ct; it++) {
                float tRoot = at[it];
                if (tRoot < 0.0f)
                    continue;
                float s = SDistance(PosBallistic(posLaunch, gravity, velocity, tRoot), lsg.apos[0]);
                if (s < sHit) {
                    sHit = s;
                    tHit = tRoot;
                }
            }
            t = tHit;
            break;
        }
        posPrev = pos;
    }

    {
        float dtLimit = D_002C4100 * g_2dded0.dt;
        pcarry->tArc = GClamp(t, pcarry->tArc - dtLimit, pcarry->tArc + dtLimit);
    }
    t = pcarry->tArc;
    ipos = 0;
    for (;;) {
        if (t < 0.1f)
            break;
        ((VECTORQW *)&aposArc[ipos])->q = PosBallistic(posLaunch, gravity, velocity, t);
        ipos++;
        if ((u32)ipos >= 29)
            break;
        t = pcarry->tArc - (float)ipos * dtStep;
    }
    ((VECTORQW *)&aposArc[ipos])->q = posLaunch;
    int cpos = ipos + 1;

    ARCDISPLAY *pdisplay = (ARCDISPLAY *)pcarry->ploDisplay;
    if (pdisplay) {
        ARCPOINT *ppoint = &pdisplay->apoint[pdisplay->cpoint];
        QW posLast = BlendX(VectorHolderFromFloat(2.0f).m_q, ((VECTORQW *)&aposArc[0])->q, VectorHolderFromFloat(-1.0f).m_q, ((VECTORQW *)&aposArc[1])->q);
        VECTORQW *ppos = (VECTORQW *)aposArc;
        for (int ipoint = 0; ipoint < ((ARCDISPLAY *)pcarry->ploDisplay)->cpoint; ipoint++) {
            MATRIX4 mat;
            ppoint--;
            if (ipoint < cpos) {
                VECTORQW *pposPoint = ppos++;
                QW pos = pposPoint->q;
                MATRIX3Q rotation = BuildOrthonormalMatrixY__FP6VECTORT0P7MATRIX3(VectorSub(pos, posLast), g_2a2dc0);
                __as__6VECTORG9VU_VECTOR(&mat.row[3], pos);
                MATRIX4 *pmat = &mat;
                *(MATRIX3Q *)pmat = rotation;
                mat.mat[2][3] = 0.0f;
                mat.mat[1][3] = 0.0f;
                mat.mat[0][3] = 0.0f;
                pmat->mat[3][3] = 1.0f;
                posLast = pos;
                ppoint->fVisible = 1.0f;
            } else {
                ppoint->fVisible = 0.0f;
            }
            ppoint->t = g_2dded0.t;
            ppoint->field_0x8 = 0;
            ppoint->mat = mat;
        }
        func_0021C5F8(pcarry->ploDisplay, posLaunch);
    }

    VECTORQW offset;
    QW posTarget = pcarry->cameraAnchor.q;
    offset.q = VectorSub(posTarget, PosLoWorld(pcarry->pjtOwner));
    float radTarget = atan2f(offset.f[1], offset.f[0]);
    float gAim = RadNormalize__Ff(radTarget - RadYawSo(pcarry->pjtOwner)) / pcarry->field_0x18;
    gAim = GClamp(gAim, -1.0f, 1.0f);
    float uAim = gAim * 0.5f + 0.5f;

    /* the two blends: EnsureAsegBlendDynamic, 3 weights a segment */
    if (fLimitRate) {
        float uDistancePrev = ((f32 *)pcarry->ablThrow)[3];
        float uAimPrev;
        if (uDistancePrev > 0.5f)
            uAimPrev = ((f32 *)pcarry->ablAim)[9] / uDistancePrev;
        else
            uAimPrev = ((f32 *)pcarry->ablAim)[3] / (1.0f - uDistancePrev);
        float dt = g_2dded0.dt;
        float duLimit = D_002C4104 * dt;
        uDistance = GClamp(uDistance, uDistancePrev - duLimit, uDistancePrev + duLimit);
        uAim = GClamp(uAim, uAimPrev - duLimit, uAimPrev + duLimit);
    }
    ((f32 *)pcarry->ablAim)[0] = (1.0f - uAim) * (1.0f - uDistance);
    ((f32 *)pcarry->ablAim)[3] = uAim * (1.0f - uDistance);
    ((f32 *)pcarry->ablAim)[6] = (1.0f - uAim) * uDistance;
    ((f32 *)pcarry->ablAim)[9] = uAim * uDistance;
    ReblendAsegbl(pcarry->pasegblAim);
    ((f32 *)pcarry->ablThrow)[0] = 1.0f - uDistance;
    ((f32 *)pcarry->ablThrow)[3] = uDistance;
    ReblendAsegbl(pcarry->pasegblThrow);
}
