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
#include "smp.h"
#include "attachpole.h"
#include "hbsk.h"
#include "xmg.h"
void FixStepAngularVelocity(STEP *pstep);
struct BLENDENTRY;
struct CARRYPART;
struct JMP;
struct RUNBLEND;
struct RUNBL;

/* fields of the attachment and of the player that the shared headers do not name yet */
#define FIELD(type, object, offset) (*(type *)((char *)(object) + (offset)))

struct ACTADJ;

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
void Member_GetPosNearJt(s32 imember, JT *pjt, f32 *pvalue, VECTORMEM *ppos, f32 *prad);
QW ApproachPointWithRamp(QW pos, QW posGoal, float dt, SMP *psmp, VECTORMEM *pvel);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
QW ComputePolarOffset(float rad, float sRadius, float z);
f32 SMinCrv(struct CRV *crv);
f32 SMaxCrv(struct CRV *crv);
f32 UMinCrv(struct CRV *crv);
f32 UMaxCrv(struct CRV *crv);
float GSmooth__FfffP3SMPPf(float g, float gGoal, float dt, SMP *psmp, float *pdg);
void SetJtHfdk__FP2JT4HFDK(ATTACH *pattach, int hfdk);
struct STEP;
void SetStepRadTarget(STEP *pstep, float rad);
float RadYawSo(struct SO *pso);
float RadNormalize__Ff(float rad);
void SetAttachSubstate(ATTACH *pattach, int substate);
void SetRunBlendU(RUNBL *prunbl, float u);
void UpdateRunBlendFootsteps(RUNBLEND *prunblend);
void DrainJtPower(JT *pjt, float power);
void FindCrvClosestPointFromU(CRV *pcrv, QW pos, float u, void *, VECTORMEM *ppos, VECTORMEM *pdir, float *pu, float *ps);
void FindCrvClosestPointAll(CRV *pcrv, QW pos, void *, void *, VECTORMEM *pdir, float *pu, float *ps);
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
float atan2f(float y, float x);
void Carry_UpdateReach(CARRYPART *pcarry);
void SolvePlainBlendWeights(JT *pjt, BLENDENTRY *aent, void *pasegbl);
void AlignStepToGround(JT *pjt, void *, int, void *);
struct SO;
ASEGCHN *PchnFindAseg(ASEG *paseg, SO *pso, int dof, int fStripOnly);
void TurnStepToLo(void *pstep, void *plo);

void RebuildJtXmg__FP2JTP3ALOfT1P6ACTADJP3XMG(JT *pjt, LO *plo, float g, LO *ploOther, ACTADJ *pactadj, XMG *pxmg);
void MatchJtXmgRail__FP2JTP3XMGP6ACTADJ(JT *pjt, XMG *pxmg, ACTADJ *pactadj);
extern VECTORMEM g_2a2da0;
extern float g_uAttachSlideScale;
extern float g_dpowerAttachDrain;
extern float g_uAttachRunBlendScale;
extern float D_002BF5C8;
extern float g_svAttachTurnDivisor;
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
    JOY *pjoy = pattach->pjt->pjoy;

    switch (pattach->kind) {
    case 0:
    case 13: {
        VECTORMEM posGoal;
        float radGoal;
        Member_GetPosNearJt(pattach->imember, pattach->pjt, &pattach->value, &posGoal, &radGoal);
        float svMax;
        if (pattach->pjt->field_0x1040 == 1)
            svMax = ((ASEGA *)pattach->pjt->field_0x1030)->svtLocal * Length(FIELD(VECTORMEM, pattach, 0xC0));
        else
            svMax = Length(FIELD(VECTORMEM, pattach, 0x100)) * ((ASEGA *)pattach->pjt->field_0x1030)->svtLocal;
        posGoal.ag[2] = posWorld.ag[2];
        SMP smp;
        smp.dtFast = 0.3f;
        smp.svFast = svMax;
        smp.svSlow = 0.0f;
        VECTORMEM vel;
        ApproachPointWithRamp(posWorld, posGoal, g_2dded0.dt, &smp, &vel);
        float svSlide;
        QW velSlide;
        if (FIsBasicDerivedFrom(pattach->ptarget, 0x26)) {
            velSlide = VectorZero();
            svSlide = 0.0f;
        } else {
            VECTORMEM dirSlide;
            VECTORMEM dirStick;
            dirSlide = ComputePolarOffset(pattach->pjt->field_0x1040 == 1 ? radGoal - 1.5707964f : radGoal + 1.5707964f, 1.0f, 0.0f);
            dirStick = ComputePolarOffset(pjoy->radStick, 1.0f, 0.0f);
            float uSlide = GLimit(g_uAttachSlideScale * LaneXMoved(DotProduct(dirSlide, dirStick)), -1.0f, 1.0f);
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
                    if (((VECTOR *)&pjt->velGoal)->y > 20.0f) {
                        if (pjt->field_0x1040 == 1)
                            SetJtHfdk__FP2JT4HFDK(pattach, 1);
                        else
                            SetJtHfdk__FP2JT4HFDK(pattach, 2);
                    } else if (((VECTOR *)&pjt->velGoal)->y < -20.0f) {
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
        if (((HBSK *)pattach->ptarget)->fLocked && pjoy->uStick > 0.0f && pattach->pasegRunA) {
            SetAttachSubstate(pattach, 4);
            void *prunbl = pattach->runA;
            SetRunBlendU((RUNBL *)prunbl, pjoy->uStick);
            SetStepRadTarget(pattach->pjt, pattach->pjt->pjoy->radStick);
            UpdateRunBlendFootsteps((RUNBLEND *)prunbl);
        } else {
            SetAttachSubstate(pattach, 0);
        }
        break;
    case 2:
        DrainJtPower(pattach->pjt, g_dpowerAttachDrain);
        if (pattach->field_0x0C == 0 ? pjoy->uStick > 0.1f : pjoy->uStick > 0.0f) {
            SetAttachSubstate(pattach, 4);
            SetRunBlendU((RUNBL *)pattach->pjt->runC, pjoy->uStick * g_uAttachRunBlendScale);
            SetStepRadTarget(pattach->pjt, pjoy->radStick);
        } else {
            SetAttachSubstate(pattach, 0);
        }
        break;
    case 4:
        SetStepRadTarget(pattach->pjt, pjoy->radStick);
        break;
    case 3: {
        ATTACHPOLE *pcrv = (ATTACHPOLE *)pattach->ptarget;
        VECTORMEM posCrv;
        VECTORMEM dirCrv;
        FindCrvClosestPointFromU(pcrv, *pattach->pjt->ppos, pattach->u, 0, &posCrv, &dirCrv, &pattach->u, &pattach->value);
        if (pcrv->fSwing && !pcrv->closed) {
            if (pattach->u < UMinCrv(pcrv) + 0.01f || pattach->u > UMaxCrv(pcrv) - 0.01f) {
                SetJmpState((JMP *)pattach->pjt->PvJmp(), 0, 0, 0);
                break;
            }
        }
        dirCrv.ag[2] = 0.0f;
        dirCrv = UnitHolderOr(dirCrv, g_2a2da0).m_q;
        float radCrv = atan2f(dirCrv.ag[1], dirCrv.ag[0]);
        VECTORMEM dirSide;
        VECTORMEM dirStick;
        dirStick = ComputePolarOffset(pjoy->radStick, 1.0f, 0.0f);
        CRV *pcrvSide = pcrv->pcrvSide;
        if (pcrvSide == 0)
            dirSide = dirCrv;
        else
            FindCrvClosestPointAll(pcrvSide, *pattach->pjt->ppos, 0, 0, &dirSide, 0, 0);
        dirSide.ag[2] = 0.0f;
        dirSide = UnitHolderOr(dirSide, g_2a2da0).m_q;
        // u is how the stick lines up with the curve here, and the run's speed fraction further down
        float u = LaneXMoved(DotProduct(dirStick, dirSide));
        switch (pattach->dirStick) {
        case 0:
            if (pjoy->uStick < 0.25f)
                pattach->dirStick = -1;
            else if (u < -0.7f)
                pattach->dirStick = 1;
            break;
        case 1:
            if (pjoy->uStick < 0.25f)
                pattach->dirStick = -1;
            else if (u > 0.7f)
                pattach->dirStick = 0;
            break;
        case -1:
            if (pjoy->uStick > 0.35f) {
                if (u >= 0.0f)
                    pattach->dirStick = 0;
                else
                    pattach->dirStick = 1;
            }
            break;
        }
        switch (pattach->dirStick) {
        case 0:
            pattach->fReverse = 0;
            break;
        case 1:
            pattach->fReverse = 1;
            break;
        }
        if (pcrv->fSwing) {
            u = 0.0f;
        } else {
            SMP smp;
            smp.svSlow = pattach->field_0x260;
            smp.dtFast = D_002BF5C8;
            smp.svFast = pattach->field_0x2A0;
            float sv;
            if (pcrv->closed) {
                sv = smp.svFast;
            } else if (pattach->fReverse) {
                GSmooth__FfffP3SMPPf(pattach->value, 50.0f, g_2dded0.dt, &smp, &sv);
                sv = -sv;
            } else {
                GSmooth__FfffP3SMPPf(pattach->value, SMaxCrv(pcrv) - 50.0f, g_2dded0.dt, &smp, &sv);
            }
            u = GLimit(pjoy->uStick, 0.0f, (sv - smp.svSlow) / (smp.svFast - smp.svSlow));
        }
        if (pattach->fReverse)
            radCrv = RadNormalize__Ff(radCrv + 3.1415927f);
        if (u > 0.0f) {
            SetAttachSubstate(pattach, 4);
            void *prunbl = pattach->runB;
            SetRunBlendU((RUNBL *)prunbl, u);
            SetStepRadTarget(pattach->pjt, radCrv);
            UpdateRunBlendFootsteps((RUNBLEND *)prunbl);
        } else {
            SetAttachSubstate(pattach, 0);
            SetStepRadTarget(pattach->pjt, radCrv);
        }
        break;
    }
    case 5:
    case 9:
        Carry_UpdateReach((CARRYPART *)pattach->carry);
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
                VECTOR *pvelGoal = (VECTOR *)&pattach->pjt->velGoal;
                pvelGoal->x = x;
                pvelGoal->y = y;
                pvelGoal->z = 0.0f;
                SolvePlainBlendWeights(pattach->pjt, (BLENDENTRY *)pattach->blendB, pattach->apasegBlendB[0]);
                float dradHeading = -((VECTOR *)&pattach->pjt->velGoal)->y / g_svAttachTurnDivisor;
                pattach->pjt->velGoal = VectorScaleX(g_2a2da0, DotProduct(pattach->pjt->velGoal, g_2a2da0));
                SetStepRadTarget(pattach->pjt, pattach->pjt->radHeading + dradHeading * g_2dded0.dt);
            } else {
                SetAttachSubstate(pattach, 9);
            }
            if (pattach->pjt == g_2e1e40)
                AlignStepToGround(pattach->pjt, D_002BF630, 3, D_002BF5D0);
            else
                AlignStepToGround(pattach->pjt, D_002BF630, 3, D_002BF600);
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
            ASEGCHN *pchn = PchnFindAseg(pasega->paseg, pattach->pjt, 1, 1);
            if (pchn) {
                pchn->panim->GetValues(pasega->tLocal, pasega->svtLocal, 0, (float *)&velGoal);
                velGoal = VectorScaleX(velGoal, ScaleFromFloat(-1.0f));
            }
        }
        pattach->pjt->velGoal = *(QW *)&velGoal;
        break;
    }
    case 11:
        if (pattach->ptarget) {
            TurnStepToLo(pattach->pjt, pattach->ptarget);
            FixStepAngularVelocity(pattach->pjt);
        }
        break;
    }

    switch (pattach->field_0x0C) {
    case 1:
        SolvePlainBlendWeights(pattach->pjt, (BLENDENTRY *)pattach->blendA, pattach->apasegBlendA[0]);
        if (pattach->pjt->ptn == pattach->ptn) {
            switch (pattach->field_0x2C) {
            case 1:
            case 2:
                if (pattach->field_0x2C == 1)
                    pattach->speed = GMax(pattach->speed, FIELD(float, pattach, 0x90));
                else
                    pattach->speed = GMax(pattach->speed, FIELD(float, pattach, 0x70));
                break;
            }
        }
        break;
    case 0:
        if (pattach->kind != 3)
            break;
        SLY *psly = pattach->pjt;
        XMG *pxmgLeft = (XMG *)psly->xmgLeft;
        XMG *pxmgRight = (XMG *)psly->xmgRight;
        RebuildJtXmg__FP2JTP3ALOfT1P6ACTADJP3XMG(psly, (LO *)psly->field_0x19D8, 5.0f, (LO *)psly->field_0x19E0, psly->alookat[3], pxmgLeft);
        RebuildJtXmg__FP2JTP3ALOfT1P6ACTADJP3XMG(psly, (LO *)psly->field_0x19D4, 5.0f, (LO *)psly->field_0x19DC, psly->alookat[4], pxmgRight);
        MatchJtXmgRail__FP2JTP3XMGP6ACTADJ(psly, pxmgLeft, psly->alookat[3]);
        MatchJtXmgRail__FP2JTP3XMGP6ACTADJ(psly, pxmgRight, psly->alookat[4]);
    }
}
