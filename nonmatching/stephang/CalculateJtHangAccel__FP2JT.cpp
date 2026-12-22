// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sly.h"
#include "phys.h"
#include "clock.h"
#include "cm.h"
#include "lm.h"
#include "matrix3q.h"
#include "vu0inline.h"

/* a vector in memory, 16-byte aligned: its lanes by index, or whole, moved to and from a vector register */
struct VECTORMEM {
    float ag[4];
    VECTORMEM &operator=(QW q)
    {
        *(QW *)this = q;
        return *this;
    }
    operator QW() const { return *(const QW *)this; }
} __attribute__((aligned(16)));

/* the effect of an impulse on an object: the change of its linear and of its angular velocity */
struct FX {
    VECTORMEM dv;
    VECTORMEM dw;
};

extern "C" QW PosLoWorld(LO *plo);
extern "C" MATRIX3Q *PmatLoWorld(LO *plo);
extern "C" QW VelocityXfAtPos(void *pxf, int, QW pos);
extern "C" float SProjectVector__FP6VECTORT0(QW vec, QW dir, VECTORMEM *pvecAlong, VECTORMEM *pvecPerp);
extern "C" float GSmoothA__FffffP4SMPAPf(float g, float dg, float gGoal, float dt, SMPA *psmpa, float *pdg);
extern "C" MATRIX3Q LoadRotateMatrix(QW rotation);
extern "C" void AnticipateJtForce__FP2JTP2SOP6VECTORT2P2FX(JT *pjt, SO *psoOther, VECTORMEM *ppos, VECTORMEM *pdv, FX *afx);

extern "C" VECTORMEM g_2a2da0, g_2a2db0, g_2a2dc0, g_2a2dd0;
extern "C" float D_002BF4F0[3];
extern "C" LM D_002BF500;
extern "C" float D_002BF508;
extern "C" float D_002BF50C;
extern "C" float D_002BF510;
extern "C" float D_002BF514;
extern "C" float D_002BF520[3];
extern "C" LM g_2bbb60;
extern "C" SMPA D_002BF530;
extern "C" float D_002BF540;
extern "C" float D_002BF544;

/* a float in lane x of a VU register, for the vmulx family: kept as a vector in memory as well */
static inline QW ScaleFromFloat(float value)
{
    VECTORMEM scale;
    scale = VectorFromFloat(value);
    return scale;
}

static inline QW ScaleFromWord(u32 word)
{
    VECTORMEM scale;
    scale = VectorFromWord(word);
    return scale;
}

static inline QW ScaleFromMemory(const float &value)
{
    VECTORMEM scale;
    scale = VectorFromMemory(value);
    return scale;
}

static inline QW ScaleFromFrame(const CLOCK *pclock)
{
    return ScaleFromMemory(pclock->dt);
}

/* the clock's first two fields as the words a lw loads */
struct CLOCKWORDS {
    u32 t;
    u32 dt;
};

/* pvector scaled to length one, or the fallback when it is too short; returns the length it had */
static inline float NormalizeOrFallback(VECTORMEM *presult, const VECTORMEM *pvector, const VECTORMEM *pfallback)
{
    QW vector = *pvector;
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < 0.0001f)
        *presult = *pfallback;
    else
        *presult = ScaleByReciprocalX(vector, length);
    return LaneXMoved(length);
}

/* the unit vector along vector, or the fallback when it is too short */
static inline QW UnitVectorOr(QW vector, QW fallback)
{
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(vector, length);
}

static inline float Length(QW vector)
{
    return LaneXMoved(SqrtX(SquaredLength(vector)));
}

static inline float GLimitLm(const LM *plm, float g)
{
    float low = plm->gMin;
    float high = plm->gMax;
    if (g < low)
        return low;
    if (high < g)
        return high;
    return g;
}

static inline float Quadratic(const float *ag, float value)
{
    return ag[0] + value * (ag[1] + value * ag[2]);
}

/* the player's acceleration while he hangs from an object (a pendulum with a sliding rope length), left in field_0x1910 */
extern "C" void CalculateJtHangAccel__FP2JT(SLY *psly)
{
    VECTORMEM posPivot;
    VECTORMEM vecToJt;
    VECTORMEM velPivot;
    VECTORMEM dir;
    MATRIX3Q matPivot;
    VECTORMEM velRelative;
    VECTORMEM velAcross;
    VECTORMEM velAlong;
    VECTORMEM axisSwing;
    VECTORMEM omega;

    posPivot = PosLoWorld(psly->ploJtcs);
    matPivot = *PmatLoWorld(psly->ploJtcs);
    velPivot = VelocityXfAtPos(psly->ploJtcs->Slot32(0), 0, posPivot);
    dir = VectorSub(PosLoWorld(psly), posPivot);
    vecToJt = dir;
    float sRope = NormalizeOrFallback(&dir, &dir, &g_2a2dc0);
    velRelative = VectorSub(psly->GetVelocityVec(), velPivot);
    float svRope = SProjectVector__FP6VECTORT0(velRelative, dir, &velAlong, &velAcross);
    axisSwing = UnitVectorOr(CrossProduct(dir, velAcross), g_2a2da0);
    float radOmega = Length(velAcross) / sRope;
    omega = VectorScaleX(axisSwing, ScaleFromFloat(radOmega));

    VECTORMEM accel;
    QW direction = dir;
    QW gravity = psly->pphys->dvGravity;
    accel = VectorSub(gravity, VectorScaleX(direction, DotProduct(gravity, direction)));
    VECTORMEM axisGravity;
    axisGravity = UnitVectorOr(CrossProduct(dir, accel), g_2a2db0);
    VECTORMEM alpha;
    alpha = VectorScaleX(axisGravity, ScaleFromFloat(Length(accel) / sRope));

    float dampSwing = GLimitLm(&D_002BF500, Quadratic(D_002BF4F0, radOmega));
    float dampTwist;
    if (psly->field_0x18D0 == 0 || psly->field_0x18D0 == 2)
        dampTwist = D_002BF508;
    else
        dampTwist = D_002BF50C;
    VECTORMEM omegaNew;
    VECTORMEM omegaAlong;
    VECTORMEM omegaAcross;
    omegaNew = ScaleAddX(omega, alpha, ScaleFromFrame(&g_2dded0));
    SProjectVector__FP6VECTORT0(omegaNew, matPivot.row[1], &omegaAlong, &omegaAcross);
    omegaNew = BlendX(ScaleFromFloat(dampSwing * g_2dded0.dt + 1.0f), omegaAlong,
                      ScaleFromFloat(dampTwist * g_2dded0.dt + 1.0f), omegaAcross);

    if (psly->field_0x18D0 == 0 || psly->field_0x18D0 == 2) {
        if (g_2dded0.t - psly->field_0x18D4 < D_002BF510) {
            float pump = g_2dded0.dt * D_002BF514;
            if (psly->field_0x18D0 == 0)
                pump = -pump;
            if (*(int *)((char *)psly + 0x18FC))
                pump = -pump;
            float speed = Length(velAcross);
            float gravityUp = -psly->pphys->gravity[2];
            float energy = (speed * 0.5f) * speed;
            pump *= GLimitLm(&g_2bbb60, Quadratic(D_002BF520, (gravityUp * vecToJt.ag[2] + energy) / gravityUp));
            omegaNew = ScaleAddX(omegaNew, matPivot.row[1], ScaleFromFloat(pump));
        }
    }

    float svRopeNew;
    float sRopeNew = GSmoothA__FffffP4SMPAPf(sRope, svRope, D_002BF544 - *(float *)((char *)psly->ploJtcs + 0x134), g_2dded0.dt,
                                             &D_002BF530, &svRopeNew);
    float sRopeShort = sRope < D_002BF544 ? sRope : D_002BF544;
    float sRopeLong = sRopeNew > D_002BF540 ? sRopeNew : D_002BF540;
    omegaNew = VectorScaleX(omegaNew, ScaleFromFloat(sRopeShort / sRopeLong));

    VECTORMEM velAnchor;
    if (psly->phangbody) {
        SO *psoHang = psly->phangbody->pso;
        FX fx;
        QW velocity = velPivot;
        QW dt = VectorHolderLoadWord((const u32 *)&g_2dded0.dt).m_q;
        QW pos = posPivot;
        QW up = g_2a2dd0;
        fx.dv = up;
        fx.dw = up;
        QW offset = VectorSub(pos, PosLoWorld(psoHang));
        velAnchor = ScaleAddTwoX(velocity, up, dt, CrossProduct(up, offset), dt);
    } else {
        velAnchor = velPivot;
    }

    VECTORMEM dirNew;
    VECTORMEM posNew;
    VECTORMEM velNew;
    MATRIX3Q matSwing;
    matSwing = LoadRotateMatrix(VectorScaleX(VectorAdd(omega, omegaNew), ScaleFromFloat(g_2dded0.dt * 0.5f)));
    dirNew = TransformVector(dir, matSwing.row[0], matSwing.row[1], matSwing.row[2]);
    QW rope = VectorScaleX(dirNew, VectorHolderFromFloat(sRopeNew).m_q);
    posNew = VectorAdd(posPivot, rope);
    velNew = VectorAdd(VectorAdd(velAnchor, CrossProduct(omegaNew, rope)),
                       VectorScaleX(dirNew, VectorHolderFromMemory(svRopeNew).m_q));
    accel = VectorSub(ScaleByReciprocalX(VectorSub(velNew, psly->GetVelocityVec()), ScaleFromMemory(g_2dded0.dt)),
                      psly->pphys->dvGravity);
    if (psly->phangbody)
        AnticipateJtForce__FP2JTP2SOP6VECTORT2P2FX(psly, psly->phangbody->pso, &posPivot, &accel, (FX *)&psly->field_0x1910);
    else
        psly->field_0x1910 = accel;
}
