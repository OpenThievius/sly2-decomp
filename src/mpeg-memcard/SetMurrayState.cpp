// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
#include "runblend.h"
#include "asega.h"
#include "xf.h"
#include "clock.h"
#include "vu0inline.h"
#include "sma.h"
#include "carrythrow.h"
#include "jtpipe.h"
#include "binoc.h"
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
extern QW g_2a2dd0;
extern SO *g_2dd5bc; /* Bentley */
struct JT;
void ScheduleJtGlance(JT *pjt);
struct EXPL;
void SendEmptyMessage(EXPL *target);
struct JMP;
void SetJmpBodyState(JMP *pjmp, int jmpbs, void *param);
struct ATTACH;
void SetAttachSubstate(ATTACH *pattach, int substate);
struct JTZAP;
void SetJtZapState(JTZAP *pzap, int state);
void SetJtPipeState(JTPIPE *ppipe, int state);
void SetBinocState(BINOC *binoc, int state);
void SetMurrayFlopState(MURRAY *, int);
void SetMurrayChargeState(MURRAY *, int);
void SetMurrayLiftState(MURRAY *, int);
void CarryThrow_SetState(CARRYTHROW *pcarry, int state);
struct SO;
void SetSoCnstrForce(SO *pso, int cnstr);
struct JT;
int func_001430C8(JT *pjt);
struct JT;
void SetJtGlance(JT *pjt, int fGlance);
void ResetRunBlendFootsteps(RUNBLEND *prunbl);
int FGadgetAcquired(int);
void ChooseMurrayThrowTarget(MURRAY *);
struct LO;
s128 PosLoWorld(LO *plo);
void SetStepRadTargetDir(STEP *pstep, QW delta);
ASEGEVENT *PeaFindAsegLabel(ASEG *paseg, int id);
void SetAsegaArriveTime(ASEGA *, float);
void RetractAsegaHandle(ASEGA **ppasega);
void RetractSmaRef(SMA **ppsma);
void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
void ReplaceSmaEx(SM *psm, ALO *paloRoot, int oidInitial, int grfapl, int mask, SMA **ppsma);
}

extern "C" void SetMurrayState(MURRAY *pmurray, int state)
{
    if (state == pmurray->state)
        return;
    switch (pmurray->state) {
    case MURRAYS_Stand:
        SetXfKind((ALO *)pmurray, pmurray->pxfLinear, 2);
        SetXfKind((ALO *)pmurray, pmurray->pxfAngular, 2);
        ScheduleJtGlance(pmurray);
        break;
    case 16: case 17: case 18:
        SetXfKind((ALO *)pmurray, pmurray->pxfLinear, 2);
        SetXfKind((ALO *)pmurray, pmurray->pxfAngular, 2);
        break;
    case MURRAYS_Flop:
        SetMurrayFlopState(pmurray, -1);
        break;
    case MURRAYS_Jump:
        if (pmurray->field_0x108C == 0) {
            LO *ploEffect = 0;
            switch (state) {
            case MURRAYS_Stand: case MURRAYS_Run: case MURRAYS_Lift: case MURRAYS_Carry: case 9: case MURRAYS_Attack: case 12:
                ploEffect = (LO *)pmurray->field_0x1A50;
                break;
            case MURRAYS_Attach:
                switch (pmurray->attachKind) {
                case 1:
                    break;
                case 3: case 4:
                    ploEffect = (LO *)pmurray->field_0x1A54;
                    break;
                default:
                    ploEffect = (LO *)pmurray->field_0x1A50;
                    break;
                }
                break;
            }
            if (ploEffect != 0) {
                ploEffect->Add();
                SendEmptyMessage((EXPL *)ploEffect);
                ploEffect->Remove();
            }
        }
        SetJmpBodyState((JMP *)pmurray->PvJmp(), -1, 0);
        break;
    case MURRAYS_Attach:
        SetAttachSubstate((ATTACH *)pmurray->PvAttach(), -1);
        break;
    case MURRAYS_Zap:
        SetJtZapState((JTZAP *)pmurray->PvZap(), -1);
        break;
    case MURRAYS_Attack:
        SetMurrayAttackState(pmurray, -1);
        break;
    case 12:
        SetMurrayChargeState(pmurray, -1);
        break;
    case MURRAYS_Lift:
        SetMurrayLiftState(pmurray, -1);
        break;
    case MURRAYS_Carry:
        SetMurrayCarryState(pmurray, -1);
        break;
    case 9:
        SetMurrayFocusState(pmurray, -1);
        break;
    case MURRAYS_CarryThrow:
        pmurray->psoCarry->Remove();
        CarryThrow_SetState((CARRYTHROW *)pmurray->PvCarry(), CARRYTHROWS_Nil);
        SetSoCnstrForce(pmurray, 0);
        break;
    case MURRAYS_Run: case 10: {
        ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
        pmurray->uPhase = pasega->tLocal / pasega->paseg->tLength;
        break;
    }
    case MURRAYS_Mash:
        pmurray->psmaPartner = 0;
        break;
    case MURRAYS_Pipe:
        SetJtPipeState((JTPIPE *)pmurray->PvPipe(), JTPIPES_Nil);
        break;
    }
    int stateOld = pmurray->state;
    pmurray->state = state;
    ASEG *pasegNew = 0;
    SM *psm = 0;
    int cAseg = 1;
    int oid = -1;
    int fSm = 4;
    float dtLabel = 0.0f;
    void *prunblend;
    pmurray->tState = g_2dded0.t;
    switch (state) {
    case MURRAYS_Stand:
        SetXfKind((ALO *)pmurray, pmurray->pxfLinear, 1);
        SetXfKind((ALO *)pmurray, pmurray->pxfAngular, 1);
        psm = pmurray->psm;
        pmurray->velGoal = g_2a2dd0;
        oid = stateOld != MURRAYS_Jump ? (stateOld != 10 ? 0x175 : 0x176) : 0x178;
        if (IsmsFindSmOptional__FP2SM3OID(psm, oid) < 0)
            oid = -1;
        fSm = func_001430C8(pmurray);
        SetJtGlance(pmurray, 1);
        break;
    case MURRAYS_Run:
        pasegNew = (ASEG *)((RUNBLEND *)pmurray->runBlendA)->pasegbl;
        prunblend = pmurray->runBlendA;
        goto startRunBlend;
    case MURRAYS_Zap:
        SetBinocState((BINOC *)pmurray->PvBinoc(), BINOCS_Nil);
        break;
    case MURRAYS_Flop:
        SetMurrayFlopState(pmurray, 0);
        pasegNew = (pmurray->pasegState3Gadget != 0 && pmurray->field_0x13E8 != 0) ? pmurray->pasegState3Gadget : pmurray->pasegState3;
        break;
    case MURRAYS_Carry:
        SetMurrayCarryState(pmurray, 0);
        pmurray->Slot90();
        return;
    case MURRAYS_Mash:
        psm = pmurray->psmState6;
        break;
    case MURRAYS_Lift:
        switch (pmurray->field_0x144C) {
        case 0:
            pasegNew = pmurray->pasegLiftFirst;
            break;
        case 1:
            pasegNew = pmurray->pasegLiftSecond;
            break;
        }
        pmurray->velGoal = g_2a2dd0;
        SetMurrayLiftState(pmurray, 0);
        break;
    case MURRAYS_ThrowAim: {
        pasegNew = (pmurray->pasegThrowAimGadget != 0 && FGadgetAcquired(0x11) != 0) ? pmurray->pasegThrowAimGadget : pmurray->pasegThrowAim;
        pmurray->velGoal = g_2a2dd0;
        ChooseMurrayThrowTarget(pmurray);
        QW posTarget = pmurray->posThrowTarget;
        SetStepRadTargetDir(pmurray, VectorSub(posTarget, PosLoWorld(pmurray)));
        break;
    }
    case MURRAYS_Throw:
        pasegNew = (pmurray->pasegThrowGadget != 0 && pmurray->field_0x143C != 0) ? pmurray->pasegThrowGadget : pmurray->pasegThrow;
        pmurray->velGoal = g_2a2dd0;
        break;
    case 9:
        SetMurrayFocusState(pmurray, 0);
        pmurray->Slot90();
        return;
    case 10:
        pasegNew = (ASEG *)((RUNBLEND *)pmurray->runBlendC)->pasegbl;
        prunblend = pmurray->runBlendC;
    startRunBlend:
        cAseg = 9;
        ResetRunBlendFootsteps((RUNBLEND *)prunblend);
        break;
    case MURRAYS_CarryThrow:
        pmurray->psoCarry->Add();
        pmurray->psoCarriedMurray = g_2dd5bc;
        CarryThrow_SetState((CARRYTHROW *)pmurray->PvCarry(), CARRYTHROWS_Hold);
        SetSoCnstrForce(pmurray, 1);
        pmurray->Slot35(g_2a2dd0);
        return;
    case 16:
        psm = pmurray->field_0x102C;
    case 17: case 18:
        SetXfKind((ALO *)pmurray, pmurray->pxfLinear, 1);
        SetXfKind((ALO *)pmurray, pmurray->pxfAngular, 1);
        pmurray->velGoal = g_2a2dd0;
        break;
    case MURRAYS_Pipe:
        SetJtPipeState((JTPIPE *)pmurray->PvPipe(), JTPIPES_Mount);
        return;
    case 21: {
        pasegNew = pmurray->pasegState21;
        VECTOR *pvel = (VECTOR *)&pmurray->velGoal;
        pvel->z = 0.0f;
        pvel->y = 0.0f;
        pvel->x = 0.0f;
        cAseg = 9;
        break;
    }
    }
    RetractAsegaHandle((ASEGA **)&pmurray->field_0x1030);
    RetractSmaRef((SMA **)&pmurray->field_0x1034);
    ApplyAsegToHandle(pasegNew, (ALO *)pmurray, 0.0f, 1.0f, cAseg, (ASEGA **)&pmurray->field_0x1030);
    ReplaceSmaEx(psm, (ALO *)pmurray, oid, cAseg, fSm, (SMA **)&pmurray->field_0x1034);
    if (pasegNew != 0 || psm != 0) {
        if (pasegNew != 0 && dtLabel == 0.0f) {
            ASEGEVENT *pdt = PeaFindAsegLabel(pasegNew, 0x1AC);
            if (pdt != 0)
                dtLabel = pdt->tLocal;
        }
        if (dtLabel != 0.0f) {
            ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
            SetAsegaArriveTime(pasega, g_2dded0.t + dtLabel / pasega->svtLocal);
        }
    }
    pmurray->Slot90();
}
