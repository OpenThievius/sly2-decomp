// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "attachpole.h"
#include "clock.h"
#include "sly.h"

#include "attach.h"
#include "asega.h"
#include "sma.h"
#include "cm.h"
#include "murray.h"
#include "so.h"
#include "crv.h"
#include "tn.h"
#include "hbsk.h"
#include "joy.h"
#include "amb.h"
#include "matrix3q.h"
#include "slypart.h"
#include "new_204250_api.h"

extern "C" void SubscribeLoObject(BASIC *plo, BASIC *ploTarget);
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
struct LO;
s128 PosLoWorld(LO *plo);
struct CONSTR;
void FindCrvClosestPointAll(CRV *pcrv, QW pos, CONSTR *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
void SetHbskHbsks(HBSK *phbsk, int hbsks);
void UnsubscribeLoObject(BASIC *plo, BASIC *ploTarget);
void UpdateStepPoxLink(SO *pso, SO *psoOther, int fAdd);
void EvaluateCrvFromU(CRV *pcrv, float u, QW *ppos, QW *pdpos);
MATRIX4 *PmatLoWorld(LO *plo);
AMB *NewEmitter(s32 sfxid);
void VirtualRefPtr_Assign(void **ppv, void *pv);
void TurnStepToLo(void *pstep, void *plo);
void FixStepAngularVelocity__FP4STEP(STEP *pstep);
void SetCmPolicy__FP2CM3CPPP5CPLCYP2SOPv(CM *pcm, int cpp, void *pcplcy, SO *pso, void *pv);
void RevokeCmPolicy__FP2CMi3CPPP5CPLCYP2SOPv(CM *pcm, int grf, int cpp, void *pcplcy, SO *pso, void *pv);
struct CARRYPART;
void Carry_SetState(CARRYPART *pcarry, int state);
void Carry_Detach(CARRYPART *pcarry);
void StopAmb(AMB *pamb, float dt);
struct JTVIEW;
void SetJtOverrideTn(struct JTVIEW *pjt, struct TN *ptnNew);
QW ConvertAloPos(LO *ploFrom, LO *ploTo, QW pos);
struct RUNBLEND;
void ResetRunBlendFootsteps(RUNBLEND *prunbl);
void RetractAsegaHandle(ASEGA **ppasega);
void RetractSmaRef(SMA **ppsma);
struct ALO;
void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
void ReplaceSma(SM *psm, ALO *paloRoot, int oidInitial, int grfapl, SMA **ppsma);
struct SLYVIEW;
void SetJtLookats(struct SLYVIEW *self, s32 grfLookat);
void SetJtJtcs(SLY *psly, int jtcs);
extern SLY *g_2e1e40;
extern QW g_2a2da0;
extern QW g_2a2dc0;
extern QW g_2a2dd0;
extern float D_FLT_002BF63C;
extern float D_FLT_002BF640;
extern QW D_002BF650;
extern CM g_cm;
extern MURRAY *g_2f7900;
}

/* a normalized direction, or `fallback` when the vector is shorter than 0.0001 */
static inline void NormalizeOrFallback(QW *presult, QW *pvector, QW fallback)
{
    QW vector = *pvector;
    QW length = SqrtX(SquaredLength(vector));
    if (LaneX(length) < 0.0001f)
        length = fallback;
    else
        length = ScaleByReciprocalX(vector, length);
    *presult = length;
}

/* an object of a kind 7 attach, as the change of substate reads it */
struct ATTACHVAULTVIEW : LO {
    u8 unknown_0x50[0x10C];
    /* 0x15C */ LO *ploPlace; /* the object whose place and heading the player takes from the vault */
};

/* sets flags of the object's world entry, or of the object itself before it has one (LO::grfSw, lo.h) */
static inline void SetGrfFlag(LO *plo, u32 grf)
{
    u32 grfCur = plo->grfSw;
    if (!(grfCur & 1))
        plo->pgrfentry->grf |= grf;
    else
        plo->grfSw = grfCur | grf;
}

extern "C" void SetAttachSubstate(ATTACH *pattach, int substate)
{
    if (substate == pattach->field_0x0C)
        return;

    switch (pattach->field_0x0C) {
    case 1:
        pattach->pjt->field_0x1038 = -1;
        break;
    case -1: {
        if (pattach->ptarget != 0 && FIsBasicDerivedFrom(pattach->ptarget, 0xA) != 0) {
            CRV *pcrv = (CRV *)pattach->ptarget;
            FindCrvClosestPointAll(pcrv, PosLoWorld(pattach->pjt), 0, 0, 0, &pattach->u, &pattach->value);
        }
        switch (pattach->kind) {
        case 1: {
            HBSK *phbsk = (HBSK *)pattach->ptarget;
            phbsk->pjt = pattach->pjt;
            SetHbskHbsks(phbsk, 2);
            if (pattach->pjt == g_2e1e40)
                pattach->pjt->apartHide[0]->Remove();
            break;
        }
        case 4: {
            LO *plo = pattach->ptarget;
            plo->HandleSpliceEvent(5, 0, 0, 0, 0);
            SubscribeLoObject(plo, pattach->pjt);
            UpdateStepPoxLink(pattach->pjt, (SO *)plo, 1);
            SLY *pjt = pattach->pjt;
            pjt->posWorld = PosLoWorld(plo);
            break;
        }
        case 3: {
            LO *plo = pattach->ptarget;
            plo->HandleSpliceEvent(5, 0, 0, 0, 0);
            SubscribeLoObject(plo, pattach->pjt);
            UpdateStepPoxLink(pattach->pjt, (SO *)plo, 1);
            pattach->dirStick = -1;
            VECTOR dpos;
            VECTOR tangent;
            EvaluateCrvFromU((CRV *)plo, pattach->u, &pattach->pjt->posWorld, (QW *)&tangent);
            // Bug: the curve's tangent is never read: the direction normalised here is dpos, of which only z is set, so fReverse
            // depends on whatever the stack held.
            dpos.z = 0.0f;
            NormalizeOrFallback((QW *)&dpos, (QW *)&dpos, g_2a2da0);
            QW dir = *(QW *)&dpos;
            MATRIX4 *pmat = PmatLoWorld(pattach->pjt);
            pattach->fReverse = LaneX(DotProduct(dir, pmat->row[0])) < D_FLT_002BF63C;
            break;
        }
        case 2: {
            AMB *pemitter = NewEmitter(0x5C);
            SetEmitterUnpositioned(pemitter, 0);
            VirtualRefPtr_Assign(&g_2e1e40->field_0x2048, pemitter);
            break;
        }
        case 0xB:
            if (pattach->ptarget != 0)
                SubscribeLoObject(pattach->ptarget, pattach->pjt);
            break;
        case 0xC:
            if (pattach->ptarget != 0)
                TurnStepToLo(pattach->pjt, pattach->ptarget);
            FixStepAngularVelocity__FP4STEP(pattach->pjt);
            break;
        }
        pattach->field_0x2C = -1;
        pattach->pjt->tJump = g_2dded0.t;
        break;
    }
    case 7:
        switch (substate) {
        case 9:
        case 10: {
            LO *plo = pattach->ptarget;
            if (((ATTACHVAULTVIEW *)plo)->ploPlace != 0) {
                QW pos = PosLoWorld(((ATTACHVAULTVIEW *)plo)->ploPlace);
                pattach->pjt->TranslateToPos(VectorSub(pos, pattach->pjt->posLocal));
                SLY *pjt = pattach->pjt;
                VectorHolder scale = VectorHolderFromMemory(pjt->field_0x1048);
                pjt->look = ScaleAddX(pos, g_2a2dc0, scale.m_q);
                SetStepRadTargetDir(pattach->pjt, PmatLoWorld(((ATTACHVAULTVIEW *)plo)->ploPlace)->row[0]);
                pattach->pjt->Slot30(&pattach->pjt->matHeading);
                pattach->pjt->Slot35(g_2a2dd0);
                pattach->pjt->Slot36(g_2a2dd0);
            }
            SetCmPolicy__FP2CM3CPPP5CPLCYP2SOPv(&g_cm, 0xA, &g_cm.cpclose, pattach->pjt, pattach->pjt->pcplcy);
            break;
        }
        }
        break;
    case 9:
    case 10:
        switch (substate) {
        case 9:
        case 10:
            break;
        default:
            RevokeCmPolicy__FP2CMi3CPPP5CPLCYP2SOPv(&g_cm, 2, 0xA, &g_cm.cpclose, 0, 0);
            break;
        }
        break;
    }

    ASEG *paseg = 0;
    SM *psm = 0;
    int grfapl = 1;
    float t = 0.0f;
    float svt = 1.0f;
    int grfLookats = 0;
    switch (substate) {
    case -1: {
        pattach->noHold = 0;
        switch (pattach->kind) {
        case 1:
            SetHbskHbsks((HBSK *)pattach->ptarget, 0);
            if (pattach->pjt == g_2e1e40)
                pattach->pjt->apartHide[0]->Add();
            break;
        case 3:
        case 4: {
            LO *plo = pattach->ptarget;
            plo->HandleSpliceEvent(6, 0, 0, 0, 0);
            UnsubscribeLoObject(plo, pattach->pjt);
            UpdateStepPoxLink(pattach->pjt, (SO *)plo, 0);
            break;
        }
        case 6:
            if (pattach->pjt->jtcs == 0)
                SetJtJtcs(pattach->pjt, -1);
            break;
        case 0xB:
            if (pattach->ptarget != 0)
                UnsubscribeLoObject(pattach->ptarget, pattach->pjt);
            pattach->pjt->field_0x130C = 0;
            pattach->pjt->field_0x9BC = -1;
            break;
        case 5:
        case 9:
            Carry_SetState((CARRYPART *)pattach->carry, -1);
            break;
        case 0xC:
            pattach->pjt->sidDefault = -1;
            Carry_Detach((CARRYPART *)pattach->pjt->PvAttachCarry());
            if (pattach->pjt == g_2e1e40)
                pattach->pjt->field_0x1BCC = 0;
            break;
        case 2:
            if (g_2e1e40->field_0x2048 != 0) {
                StopAmb((AMB *)g_2e1e40->field_0x2048, 0.0f);
                VirtualRefPtr_Assign(&g_2e1e40->field_0x2048, 0);
            }
            break;
        }
        TN *ptn = pattach->pjt->ptn;
        if (ptn != 0) {
            if (ptn == pattach->ptn)
                SetJtOverrideTn((struct JTVIEW *)pattach->pjt, 0);
            else if (ptn == *(TN **)pattach->imember)
                SetJtOverrideTn((struct JTVIEW *)pattach->pjt, 0);
        }
        pattach->pjt->field_0x1038 = -1;
        pattach->kind = -1;
        pattach->field_0x0C = -1;
        pattach->ptarget = 0;
        pattach->imember = 0;
        pattach->u = pattach->value = 0.0f;
        pattach->field_0x4FC = -1;
        pattach->field_0x34 = 0;
        break;
    }
    case 0:
    case 5:
        switch (pattach->kind) {
        case 0xD:
            if (substate == 0) {
                paseg = pattach->pasegHangIdle;
            } else {
        case 0:
                paseg = pattach->apasegBlendA[1];
            }
            grfapl = 9;
            break;
        case 2:
            paseg = pattach->pasegPipeIdle;
            grfapl = 9;
            break;
        case 1:
            psm = pattach->psmRope;
            grfapl = 1;
            break;
        case 4:
            paseg = pattach->pasegRopeHang;
            grfapl = 9;
            grfLookats = 7;
            break;
        case 3:
            if (((ATTACHPOLE *)pattach->ptarget)->fSwing != 0 && pattach->pasegSwing != 0) {
                paseg = pattach->pasegSwing;
                pattach->uLean = pattach->duLean = 0.0f;
            } else {
                paseg = pattach->pasegPole;
            }
            grfapl = 9;
            grfLookats = 0x1F;
            break;
        case 6:
        case 7:
            paseg = pattach->pasegRail;
            grfapl = 9;
            break;
        case 5:
        case 9:
            pattach->carryTarget = pattach->ptarget;
            svt = 0.0f;
            Carry_SetState((CARRYPART *)pattach->carry, 0);
            paseg = pattach->pasegCarry;
            t = pattach->pasegCarry->tLength * 0.5f;
            break;
        case 0xA:
            if (D_FLT_002BF640 <= pattach->pjt->pjoy->uStick)
                paseg = pattach->pasegLadderUp;
            else
                paseg = pattach->pasegLadderDown;
            break;
        case 0xB:
            if (pattach->field_0x4FC != 0x15) {
                paseg = pattach->pasegSpecial;
            } else {
                paseg = (ASEG *)g_2f7900->field_0x1AF0;
                if (paseg == 0)
                    paseg = pattach->pasegSpecial;
            }
            break;
        case 0xC:
            paseg = pattach->pasegPeek;
            break;
        }
        pattach->pjt->velGoal = g_2a2dd0;
        break;
    case 1:
        switch (pattach->kind) {
        case 0:
            paseg = pattach->apasegBlendA[0];
            if (pattach->pjt->ptn == 0) {
                if (FIsBasicDerivedFrom(pattach->ptarget, 0xC) != 0) {
                    LO *plo = pattach->ptarget;
                    TN *ptn = *(TN **)((char *)plo + 0x190);
                    if (ptn != 0) {
                        SetJtOverrideTn((struct JTVIEW *)pattach->pjt, ptn);
                    } else {
                        ResetJtDynamicTunnel__FP2JT(pattach);
                        pattach->ptn->pcrv = (CRV *)plo;
                        SetJtOverrideTn((struct JTVIEW *)pattach->pjt, pattach->ptn);
                    }
                } else if (FIsBasicDerivedFrom(pattach->ptarget, 0x22) != 0) {
                    LO *plo = pattach->ptarget;
                    TN *ptn = *(TN **)((char *)plo + 0xE0);
                    if (ptn != 0) {
                        SetJtOverrideTn((struct JTVIEW *)pattach->pjt, ptn);
                    } else {
                        ResetJtDynamicTunnel__FP2JT(pattach);
                        pattach->ptn->fFakeCylinder = 1;
                        TN *ptnFake = pattach->ptn;
                        ptnFake->posFake = ConvertAloPos(0, pattach->ptn, PosLoWorld(plo));
                        pattach->ptn->sRadFake = *(float *)((char *)plo + 0x10C);
                        SetJtOverrideTn((struct JTVIEW *)pattach->pjt, pattach->ptn);
                    }
                } else if (FIsBasicDerivedFrom(pattach->ptarget, 0x26) != 0) {
                    LO *plo = pattach->ptarget;
                    TN *ptn = *(TN **)((char *)plo + 0xE0);
                    if (ptn != 0) {
                        SetJtOverrideTn((struct JTVIEW *)pattach->pjt, ptn);
                    } else {
                        ResetJtDynamicTunnel__FP2JT(pattach);
                        MATRIX4 *pmat = PmatLoWorld(plo);
                        QW dir = D_002BF650;
                        dir = TransformVectorRowsFirst(dir, pmat->row[0], pmat->row[1], pmat->row[2]);
                        StoreLaneXWord((float *)pattach->ptn->pstep + 4, dir);
                        ((float *)pattach->ptn->pstep)[8] = LaneYInGeneralRegister(dir);
                        ((float *)pattach->ptn->pstep)[12] = LaneZInGeneralRegister(dir);
                        SetJtOverrideTn((struct JTVIEW *)pattach->pjt, pattach->ptn);
                    }
                }
            }
            break;
        case 0xD:
            paseg = pattach->apasegBlendA[0];
            break;
        }
        grfapl = 9;
        break;
    case 4:
        switch (pattach->kind) {
        case 3:
            paseg = pattach->pasegRunB;
            ResetRunBlendFootsteps((RUNBLEND *)pattach->runB);
            break;
        case 1:
            paseg = pattach->pasegRunA;
            ResetRunBlendFootsteps((RUNBLEND *)pattach->runA);
            break;
        case 2:
            paseg = pattach->pjt->pasegRunC;
            ResetRunBlendFootsteps((RUNBLEND *)pattach->pjt->runC);
            break;
        }
        grfapl = 9;
        break;
    case 3:
        paseg = pattach->apasegBlendA[3];
        pattach->pjt->velGoal = g_2a2dd0;
        break;
    case 2:
        paseg = pattach->apasegBlendA[2];
        pattach->pjt->velGoal = g_2a2dd0;
        break;
    case 7: {
        LO *plo = pattach->ptarget;
        paseg = pattach->pasegVault;
        if (((ATTACHVAULTVIEW *)plo)->ploPlace != 0) {
            MATRIX3Q mat = *(MATRIX3Q *)PmatLoWorld(((ATTACHVAULTVIEW *)plo)->ploPlace);
            SetStepRadTargetDir(pattach->pjt, mat.row[0]);
        }
        pattach->pjt->velGoal = g_2a2dd0;
        plo->HandleSpliceEvent(5, 0, 0, 0, 0);
        break;
    }
    case 8:
        paseg = pattach->pasegVaultEnd;
        pattach->pjt->velGoal = g_2a2dd0;
        pattach->ptarget->HandleSpliceEvent(6, 0, 0, 0, 0);
        break;
    case 9:
        psm = pattach->psmZip;
        if (pattach->field_0x0C == 7) {
            SetGrfFlag(pattach->pjt, 0x10);
            if (pattach->pjt == g_2e1e40) {
                SetGrfFlag(pattach->pjt->apartHide[0], 0x10);
                SetGrfFlag(g_2e1e40->apartHide[1], 0x10);
            }
        }
        pattach->pjt->velGoal = g_2a2dd0;
        break;
    case 10:
        paseg = pattach->apasegBlendB[0];
        pattach->pjt->field_0x1038 = -1;
        grfapl = 9;
        pattach->pjt->velGoal = g_2a2dd0;
        break;
    }
    pattach->field_0x0C = substate;
    pattach->tSubstate = g_2dded0.t;
    if (substate != -1) {
        RetractAsegaHandle((ASEGA **)&pattach->pjt->field_0x1030);
        RetractSmaRef((SMA **)&pattach->pjt->field_0x1034);
        ApplyAsegToHandle(paseg, (ALO *)pattach->pjt, t, svt, grfapl, (ASEGA **)&pattach->pjt->field_0x1030);
        ReplaceSma(psm, (ALO *)pattach->pjt, -1, grfapl, (SMA **)&pattach->pjt->field_0x1034);
        pattach->pjt->Slot90();
        if (FIsBasicDerivedFrom((LO *)pattach->pjt, CID_SLY) != 0)
            SetJtLookats((struct SLYVIEW *)pattach->pjt, grfLookats);
    }
}
