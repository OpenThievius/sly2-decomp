// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "attach.h"
#include "sly.h"
#include "joy.h"
#include "asega.h"
#include "crv.h"
#include "clock.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorops.h"

/* fields of the attachment and of the player that the shared headers do not name yet */
#define FIELD(type, object, offset) (*(type *)((char *)(object) + (offset)))

/* a smoothing block: the fast and the slow speed and the time constant */
struct SMP {
    float svFast;
    float svSlow;
    float dtFast;
};

struct CHNOBJ {
    virtual void Slot1();
    virtual void Slot2();
    virtual void Evaluate(int, VECTORMEM *pvec, float t, float rate); /* 3 */
};
struct CHN {
    void *field_0x0;
    CHNOBJ *pobj;
};
struct ACTADJ;
struct XMG;

extern "C" {
QW PosLoWorld(LO *plo);
void Member_GetPosNearJt(s32 imember, JT *pjt, f32 *pvalue, VECTORMEM *ppos, f32 *prad);
QW PosSmooth(QW pos, QW posGoal, float dt, SMP *psmp, VECTORMEM *pvel);
int FIsBasicDerivedFrom(void *pbasic, int cid);
QW SetVectorCylind__FP6VECTORfff(float rad, float sRadius, float z);
float SMinCrv(CRV *pcrv);
float SMaxCrv(CRV *pcrv);
float UMinCrv(CRV *pcrv);
float UMaxCrv(CRV *pcrv);
float GSmooth__FfffP3SMPPf(float g, float gGoal, float dt, SMP *psmp, float *pdg);
void SetJtHfdk__FP2JT4HFDK(ATTACH *pattach, int hfdk);
void SetStepRadTarget(JT *pjt, float rad);
float RadYawSo(JT *pjt);
float RadNormalize__Ff(float rad);
void SetAttachSubstate(ATTACH *pattach, int substate);
void SetRunBlendU(void *prunbl, float u);
void UpdateRunBlendFootsteps(void *prunbl);
void DrainJtPower(JT *pjt, float power);
void FindCrvClosestPointFromU(CRV *pcrv, QW pos, float u, void *, VECTORMEM *ppos, VECTORMEM *pdir, float *pu, float *ps);
void FindCrvClosestPointAll(CRV *pcrv, QW pos, void *, void *, VECTORMEM *pdir, float *pu, float *ps);
void SetJmpState(void *pjmp, int state, int, int);
float atan2f(float y, float x);
void func_001CC2E8(void *pcarry);
void SolvePlainBlendWeights(JT *pjt, void *pblend, void *pasegbl);
void func_00205910(JT *pjt, void *, int, void *);
CHN *PchnFindAseg(ASEG *paseg, JT *pjt, int, int);
void func_002046F0(JT *pjt, LO *plo);
void FixStepAngularVelocity__FP4STEP(JT *pjt);
void RebuildJtXmg__FP2JTP3ALOfT1P6ACTADJP3XMG(JT *pjt, LO *plo, float g, LO *ploOther, ACTADJ *pactadj, XMG *pxmg);
void MatchJtXmgRail__FP2JTP3XMGP6ACTADJ(JT *pjt, XMG *pxmg, ACTADJ *pactadj);
extern VECTORMEM g_2a2da0;
extern float D_002BF5BC;
extern float D_002BF5C0;
extern float D_002BF5C4;
extern float D_002BF5C8;
extern float D_002BF5CC;
extern JT *g_2e1e40;
extern s32 D_002BF5D0[];
extern s32 D_002BF600[];
extern s32 D_002BF630[];
}

static inline float Length(QW vector)
{
    return LaneXMoved(HolderOf(SqrtX(SquaredLength(vector))).m_q);
}

static inline QW RotateByRows(const MATRIX3Q &mat, QW vector)
{
    return RowDots(mat.row[0], mat.row[1], mat.row[2], vector);
}

static inline float LengthXy(QW vector)
{
    return LaneXMoved(SqrtX(SquaredLengthXy(vector)));
}

static inline float GLimit(float g, float low, float high)
{
    if (g < low)
        return low;
    if (high < g)
        return high;
    return g;
}

static inline float GMin(float gA, float gB)
{
    return gB < gA ? gB : gA;
}

static inline float GMax(float gA, float gB)
{
    return gB > gA ? gB : gA;
}

static inline float Absolute(float g)
{
    return __builtin_fabsf(g);
}

extern "C" void UpdateAttachMotion(ATTACH *pattach)
{
    VECTORMEM posWorld;
    VECTORMEM velWorld;
    posWorld = PosLoWorld(pattach->pjt);
    velWorld = pattach->pjt->GetVelocityVec();
    JOY *pjoy = FIELD(JOY *, pattach->pjt, 0x150);

    switch (pattach->kind) {
    case 0:
    case 13: {
        VECTORMEM posGoal;
        float radGoal;
        Member_GetPosNearJt(pattach->imember, pattach->pjt, &pattach->value, &posGoal, &radGoal);
        float svMax;
        if (pattach->pjt->field_0x1040 == 1)
            svMax = FIELD(float, pattach->pjt->field_0x1030, 0x40) * Length(FIELD(VECTORMEM, pattach, 0xC0));
        else
            svMax = Length(FIELD(VECTORMEM, pattach, 0x100)) * FIELD(float, pattach->pjt->field_0x1030, 0x40);
        posGoal.ag[2] = posWorld.ag[2];
        SMP smp;
        smp.dtFast = 0.3f;
        smp.svFast = svMax;
        smp.svSlow = 0.0f;
        VECTORMEM vel;
        PosSmooth(posWorld, posGoal, g_2dded0.dt, &smp, &vel);
        float svSlide;
        QW velSlide;
        if (FIsBasicDerivedFrom(pattach->ptarget, 0x26)) {
            velSlide = VectorZero();
            svSlide = 0.0f;
        } else {
            VECTORMEM dirSlide;
            VECTORMEM dirStick;
            dirSlide = SetVectorCylind__FP6VECTORfff(pattach->pjt->field_0x1040 == 1 ? radGoal - 1.5707964f : radGoal + 1.5707964f, 1.0f, 0.0f);
            dirStick = SetVectorCylind__FP6VECTORfff(pjoy->radStick, 1.0f, 0.0f);
            float uSlide = GLimit(D_002BF5BC * LaneXMoved(DotProduct(dirSlide, dirStick)), -1.0f, 1.0f);
            uSlide *= pjoy->uStick;
            if (Absolute(uSlide) < 0.2f)
                uSlide = 0.0f;
            svSlide = uSlide * svMax;
            svSlide = GMin(Sqrt(svMax * svMax - LaneXMoved(SquaredLength(vel))), svSlide);
            float sv;
            CRV *pcrv;
            if (FIsBasicDerivedFrom(pattach->ptarget, 0xC) && !(pcrv = (CRV *)pattach->ptarget)->closed) {
                float svLow;
                float svHigh;
                GSmooth__FfffP3SMPPf(pattach->value, SMinCrv(pcrv) + 30.0f, g_2dded0.dt, &smp, &svLow);
                GSmooth__FfffP3SMPPf(pattach->value, SMaxCrv(pcrv) - 30.0f, g_2dded0.dt, &smp, &svHigh);
                sv = GLimit(svSlide, svLow, svHigh);
            } else {
                sv = svSlide;
            }
            velSlide = VectorScaleX(dirSlide, ScaleFromFloat(sv));
        }
        pattach->pjt->velGoal = VectorScaleX(RotateByRows(pattach->pjt->matHeading, VectorAdd(vel, velSlide)), ScaleFromFloat(-1.0f));
        int substate;
        if (Length(pattach->pjt->velGoal) > 25.0f) {
            substate = 1;
            if (pattach->kind == 0) {
                if (Length(vel) > 45.0f)
                    SetJtHfdk__FP2JT4HFDK(pattach, 0);
                else {
                    JT *pjt = pattach->pjt;
                    if (FIELD(float, pjt, 0x194) > 20.0f) {
                        if (pjt->field_0x1040 == 1)
                            SetJtHfdk__FP2JT4HFDK(pattach, 1);
                        else
                            SetJtHfdk__FP2JT4HFDK(pattach, 2);
                    } else if (FIELD(float, pjt, 0x194) < -20.0f) {
                        if (pjt->field_0x1040 == 1)
                            SetJtHfdk__FP2JT4HFDK(pattach, 2);
                        else
                            SetJtHfdk__FP2JT4HFDK(pattach, 1);
                    }
                }
            }
        } else {
            substate = 0;
            if (FIsBasicDerivedFrom(pattach->ptarget, 0xC)) {
                CRV *pcrv = (CRV *)pattach->ptarget;
                if (svSlide < -25.0f && (FIELD(int, pcrv, 0x1BC) & 1)) {
                    substate = pattach->kind == 0 && pattach->pjt->field_0x1040 == 0 ? 3 : 2;
                } else if (svSlide > 25.0f && (FIELD(int, pcrv, 0x1BC) & 2)) {
                    substate = pattach->kind == 0 && pattach->pjt->field_0x1040 == 0 ? 2 : 3;
                }
            }
            if (pattach->kind == 0)
                SetJtHfdk__FP2JT4HFDK(pattach, 3);
        }
        SetStepRadTarget(pattach->pjt, radGoal);
        if (pattach->field_0x0C == 5) {
            if (Absolute(RadNormalize__Ff(RadYawSo(pattach->pjt) - radGoal)) > 0.25f)
                substate = 5;
        }
        SetAttachSubstate(pattach, substate);
        break;
    }
    case 1:
        if (FIELD(int, pattach->ptarget, 0x18C) && pjoy->uStick > 0.0f && FIELD(int, pattach, 0x184)) {
            SetAttachSubstate(pattach, 4);
            void *prunbl = pattach->runA;
            SetRunBlendU(prunbl, pjoy->uStick);
            SetStepRadTarget(pattach->pjt, FIELD(JOY *, pattach->pjt, 0x150)->radStick);
            UpdateRunBlendFootsteps(prunbl);
        } else {
            SetAttachSubstate(pattach, 0);
        }
        break;
    case 2:
        DrainJtPower(pattach->pjt, D_002BF5C0);
        if (pattach->field_0x0C == 0 ? pjoy->uStick > 0.1f : pjoy->uStick > 0.0f) {
            SetAttachSubstate(pattach, 4);
            SetRunBlendU((char *)pattach->pjt + 0x1C30, pjoy->uStick * D_002BF5C4);
            SetStepRadTarget(pattach->pjt, pjoy->radStick);
        } else {
            SetAttachSubstate(pattach, 0);
        }
        break;
    case 4:
        SetStepRadTarget(pattach->pjt, pjoy->radStick);
        break;
    case 3: {
        CRV *pcrv = (CRV *)pattach->ptarget;
        VECTORMEM posCrv;
        VECTORMEM dirCrv;
        FindCrvClosestPointFromU(pcrv, *pattach->pjt->ppos, FIELD(float, pattach, 0x1C), 0, &posCrv, &dirCrv, &FIELD(float, pattach, 0x1C),
                                 &pattach->value);
        if (FIELD(int, pcrv, 0x1BC) && !pcrv->closed) {
            if (FIELD(float, pattach, 0x1C) < UMinCrv(pcrv) + 0.01f || FIELD(float, pattach, 0x1C) > UMaxCrv(pcrv) - 0.01f) {
                SetJmpState(pattach->pjt->PvJmp(), 0, 0, 0);
                break;
            }
        }
        dirCrv.ag[2] = 0.0f;
        dirCrv = UnitHolderOr(dirCrv, g_2a2da0).m_q;
        float radCrv = atan2f(dirCrv.ag[1], dirCrv.ag[0]);
        VECTORMEM dirSide;
        VECTORMEM dirStick;
        dirStick = SetVectorCylind__FP6VECTORfff(pjoy->radStick, 1.0f, 0.0f);
        CRV *pcrvSide = FIELD(CRV *, pcrv, 0x1C8);
        if (pcrvSide == 0)
            dirSide = dirCrv;
        else
            FindCrvClosestPointAll(pcrvSide, *pattach->pjt->ppos, 0, 0, &dirSide, 0, 0);
        dirSide.ag[2] = 0.0f;
        dirSide = UnitHolderOr(dirSide, g_2a2da0).m_q;
        float u = LaneXMoved(DotProduct(dirStick, dirSide));
        switch (FIELD(int, pattach, 0x28)) {
        case 0:
            if (pjoy->uStick < 0.25f)
                FIELD(int, pattach, 0x28) = -1;
            else if (u < -0.7f)
                FIELD(int, pattach, 0x28) = 1;
            break;
        case 1:
            if (pjoy->uStick < 0.25f)
                FIELD(int, pattach, 0x28) = -1;
            else if (u > 0.7f)
                FIELD(int, pattach, 0x28) = 0;
            break;
        case -1:
            if (pjoy->uStick > 0.35f) {
                if (u >= 0.0f)
                    FIELD(int, pattach, 0x28) = 0;
                else
                    FIELD(int, pattach, 0x28) = 1;
            }
            break;
        }
        switch (FIELD(int, pattach, 0x28)) {
        case 0:
            FIELD(int, pattach, 0x24) = 0;
            break;
        case 1:
            FIELD(int, pattach, 0x24) = 1;
            break;
        }
        if (FIELD(int, pcrv, 0x1BC)) {
            u = 0.0f;
        } else {
            SMP smp;
            smp.svSlow = pattach->field_0x260;
            smp.dtFast = D_002BF5C8;
            smp.svFast = pattach->field_0x2A0;
            float sv;
            if (pcrv->closed) {
                sv = smp.svFast;
            } else if (FIELD(int, pattach, 0x24)) {
                GSmooth__FfffP3SMPPf(pattach->value, 50.0f, g_2dded0.dt, &smp, &sv);
                sv = -sv;
            } else {
                GSmooth__FfffP3SMPPf(pattach->value, SMaxCrv(pcrv) - 50.0f, g_2dded0.dt, &smp, &sv);
            }
            u = GLimit(pjoy->uStick, 0.0f, (sv - smp.svSlow) / (smp.svFast - smp.svSlow));
        }
        if (FIELD(int, pattach, 0x24))
            radCrv = RadNormalize__Ff(radCrv + 3.1415927f);
        if (u > 0.0f) {
            SetAttachSubstate(pattach, 4);
            void *prunbl = pattach->runB;
            SetRunBlendU(prunbl, u);
            SetStepRadTarget(pattach->pjt, radCrv);
            UpdateRunBlendFootsteps(prunbl);
        } else {
            SetAttachSubstate(pattach, 0);
            SetStepRadTarget(pattach->pjt, radCrv);
        }
        break;
    }
    case 5:
    case 9:
        func_001CC2E8(pattach->carry);
        break;
    case 8:
        switch (pattach->field_0x0C) {
        case 7:
        case 8:
            break;
        default:
            if (pjoy->uStick > 0.0f) {
                SetAttachSubstate(pattach, 10);
                char *pblendY = (char *)pattach + 0x390;
                if (FIELD(int, pblendY, 4) == 0)
                    pblendY = (char *)pattach + 0x370;
                float svY = LengthXy(FIELD(VECTORMEM, pblendY, 0x10));
                float svX = LengthXy(FIELD(VECTORMEM, pattach, 0x360));
                float x = -pjoy->yLeft * svY;
                float y = pjoy->xLeft * svX;
                float *pvelGoal = (float *)&pattach->pjt->velGoal;
                pvelGoal[0] = x;
                pvelGoal[1] = y;
                pvelGoal[2] = 0.0f;
                SolvePlainBlendWeights(pattach->pjt, pattach->blendB, FIELD(void *, pattach, 0x430));
                float dradHeading = -FIELD(float, pattach->pjt, 0x194) / D_002BF5CC;
                FIELD(VECTORMEM, pattach->pjt, 0x190) = VectorScaleX(g_2a2da0, DotProduct(FIELD(VECTORMEM, pattach->pjt, 0x190), g_2a2da0));
                SetStepRadTarget(pattach->pjt, pattach->pjt->radHeading + dradHeading * g_2dded0.dt);
            } else {
                SetAttachSubstate(pattach, 9);
            }
            if (pattach->pjt == g_2e1e40)
                func_00205910(pattach->pjt, D_002BF630, 3, D_002BF5D0);
            else
                func_00205910(pattach->pjt, D_002BF630, 3, D_002BF600);
            break;
        }
        break;
    case 10: {
        VECTORMEM velGoal;
        velGoal.ag[2] = 0.0f;
        velGoal.ag[1] = 0.0f;
        velGoal.ag[0] = 0.0f;
        ASEGA *pasega = (ASEGA *)pattach->pjt->field_0x1030;
        if (pasega) {
            CHN *pchn = PchnFindAseg(pasega->paseg, pattach->pjt, 1, 1);
            if (pchn) {
                pchn->pobj->Evaluate(0, &velGoal, pasega->tLocal, FIELD(float, pasega, 0x40));
                velGoal = VectorScaleX(velGoal, ScaleFromFloat(-1.0f));
            }
        }
        FIELD(VECTORMEM, pattach->pjt, 0x190) = velGoal;
        break;
    }
    case 11:
        if (pattach->ptarget) {
            func_002046F0(pattach->pjt, pattach->ptarget);
            FixStepAngularVelocity__FP4STEP(pattach->pjt);
        }
        break;
    }

    switch (pattach->field_0x0C) {
    case 1:
        SolvePlainBlendWeights(pattach->pjt, pattach->blendA, FIELD(void *, pattach, 0x170));
        if (FIELD(void *, pattach->pjt, 0x1024) == FIELD(void *, pattach, 0x68)) {
            switch (FIELD(int, pattach, 0x2C)) {
            case 1:
            case 2:
                if (FIELD(int, pattach, 0x2C) == 1)
                    FIELD(float, pattach, 0x50) = GMax(FIELD(float, pattach, 0x50), FIELD(float, pattach, 0x90));
                else
                    FIELD(float, pattach, 0x50) = GMax(FIELD(float, pattach, 0x50), FIELD(float, pattach, 0x70));
                break;
            }
        }
        break;
    case 0:
        if (pattach->kind != 3)
            break;
        SLY *psly = pattach->pjt;
        XMG *pxmgA = (XMG *)((char *)psly + 0x1520);
        XMG *pxmgB = (XMG *)((char *)psly + 0x1620);
        RebuildJtXmg__FP2JTP3ALOfT1P6ACTADJP3XMG(psly, FIELD(LO *, psly, 0x19D8), 5.0f, FIELD(LO *, psly, 0x19E0), FIELD(ACTADJ *, psly, 0x19F0), pxmgA);
        RebuildJtXmg__FP2JTP3ALOfT1P6ACTADJP3XMG(psly, FIELD(LO *, psly, 0x19D4), 5.0f, FIELD(LO *, psly, 0x19DC), FIELD(ACTADJ *, psly, 0x19F4), pxmgB);
        MatchJtXmgRail__FP2JTP3XMGP6ACTADJ(psly, pxmgA, FIELD(ACTADJ *, psly, 0x19F0));
        MatchJtXmgRail__FP2JTP3XMGP6ACTADJ(psly, pxmgB, FIELD(ACTADJ *, psly, 0x19F4));
    }
}
