// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "murray.h"
#include "asega.h"
#include "xf.h"
#include "clock.h"
#include "vu0inline.h"
extern "C" {
extern QW g_2a2dd0;
extern SO *g_2dd5bc; /* the Bentley: InitBentley stores it */
void SetXfKind(void *, XF *, int);
void ScheduleJtGlance(void *);
void SendEmptyMessage(void *);
void SetJmpBodyState(void *, int, int);
void SetAttachSubstate(void *, int);
void SetJtZapState(void *, int);
void SetJtPipeState(void *, int);
void SetBinocState(void *, int);
void func_001B6DA8(MURRAY *, int);
void SetMurrayAttackState(MURRAY *, int);
void func_001B8D30(MURRAY *, int);
void SetMurrayLiftState(MURRAY *, int);
void SetMurrayCarryState(MURRAY *, int);
void func_001B5D30(MURRAY *, int);
void CarryThrow_SetState(void *, int);
void SetSoCnstrForce(void *, int);
int IsmsFindSmOptional__FP2SM3OID(SM *, int);
int func_001430C8(void *);
void func_00142868(void *, int);
void ResetRunBlendFootsteps(void *);
int FGadgetAcquired(int);
void ChooseMurrayThrowTarget(MURRAY *);
QW PosLoWorld(LO *);
void SetStepRadTargetDir(void *, QW);
float *PeaFindAsegLabel(ASEG *, int);
void func_00131A90(ASEGA *, float);
void RetractAsegaHandle(void *);
void RetractSmaRef(void *);
void ApplyAsegToHandle(ASEG *, void *, int, void *, float, float);
void func_001F14F8(SM *, void *, int, int, int, void *);
}

/* Words of MURRAY that murray.h leaves inside its run blend parts or in JT's gap at 0x102C: the animations of states 1, 6, 10 and 16
   (one reader here) */
struct MURRAYSTATEANIMS {
    u8 unknown_0x0[0x102C];
    /* 0x102C */ SM *psmState16;
    u8 unknown_0x1030[0x2F0];
    /* 0x1320 */ u8 footstepsState1[0x4];
    /* 0x1324 */ ASEG *pasegState1;
    u8 unknown_0x1328[0x1F8];
    /* 0x1520 */ SM *psmState6;
    u8 unknown_0x1524[0x1C];
    /* 0x1540 */ u8 footstepsState10[0x4];
    /* 0x1544 */ ASEG *pasegState10;
};

extern "C" void SetMurrayState(MURRAY *pmurray, int state)
{
    if (state == pmurray->state)
        return;
    switch (pmurray->state) {
    case 0:
        SetXfKind(pmurray, pmurray->pxfLinear, 2);
        SetXfKind(pmurray, pmurray->pxfAngular, 2);
        ScheduleJtGlance(pmurray);
        break;
    case 16: case 17: case 18:
        SetXfKind(pmurray, pmurray->pxfLinear, 2);
        SetXfKind(pmurray, pmurray->pxfAngular, 2);
        break;
    case 3:
        func_001B6DA8(pmurray, -1);
        break;
    case 2:
        if (pmurray->field_0x108C == 0) {
            LO *pexpl = 0;
            switch (state) {
            case 0: case 1: case 4: case 5: case 9: case 11: case 12:
                pexpl = (LO *)pmurray->field_0x1A50;
                break;
            case 13:
                switch (pmurray->attachKind) {
                case 1:
                    break;
                case 3: case 4:
                    pexpl = (LO *)pmurray->field_0x1A54;
                    break;
                default:
                    pexpl = (LO *)pmurray->field_0x1A50;
                    break;
                }
                break;
            }
            if (pexpl != 0) {
                pexpl->Add();
                SendEmptyMessage(pexpl);
                pexpl->Remove();
            }
        }
        SetJmpBodyState(pmurray->PvJmp(), -1, 0);
        break;
    case 13:
        SetAttachSubstate(pmurray->PvAttach(), -1);
        break;
    case 14:
        SetJtZapState(pmurray->PvZap(), -1);
        break;
    case 11:
        SetMurrayAttackState(pmurray, -1);
        break;
    case 12:
        func_001B8D30(pmurray, -1);
        break;
    case 4:
        SetMurrayLiftState(pmurray, -1);
        break;
    case 5:
        SetMurrayCarryState(pmurray, -1);
        break;
    case 9:
        func_001B5D30(pmurray, -1);
        break;
    case 15:
        pmurray->psoCarry->Remove();
        CarryThrow_SetState(pmurray->PvCarry(), -1);
        SetSoCnstrForce(pmurray, 0);
        break;
    case 1: case 10: {
        ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
        pmurray->uPhase = pasega->tLocal / pasega->paseg->tLength;
        break;
    }
    case 6:
        pmurray->psmaPartner = 0;
        break;
    case 20:
        SetJtPipeState(pmurray->PvPipe(), -1);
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
    void *pfootsteps;
    pmurray->tState = g_2dded0.t;
    switch (state) {
    case 0:
        SetXfKind(pmurray, pmurray->pxfLinear, 1);
        SetXfKind(pmurray, pmurray->pxfAngular, 1);
        psm = pmurray->psm;
        pmurray->velGoal = g_2a2dd0;
        oid = stateOld != 2 ? (stateOld != 10 ? 0x175 : 0x176) : 0x178;
        if (IsmsFindSmOptional__FP2SM3OID(psm, oid) < 0)
            oid = -1;
        fSm = func_001430C8(pmurray);
        func_00142868(pmurray, 1);
        break;
    case 1:
        pasegNew = ((MURRAYSTATEANIMS *)pmurray)->pasegState1;
        pfootsteps = ((MURRAYSTATEANIMS *)pmurray)->footstepsState1;
        goto blend;
    case 14:
        SetBinocState(pmurray->PvBinoc(), -1);
        break;
    case 3:
        func_001B6DA8(pmurray, 0);
        pasegNew = (pmurray->pasegState3Gadget != 0 && pmurray->field_0x13E8 != 0) ? pmurray->pasegState3Gadget : pmurray->pasegState3;
        break;
    case 5:
        SetMurrayCarryState(pmurray, 0);
        pmurray->Slot90();
        return;
    case 6:
        psm = ((MURRAYSTATEANIMS *)pmurray)->psmState6;
        break;
    case 4:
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
    case 7: {
        pasegNew = (pmurray->pasegThrowAimGadget != 0 && FGadgetAcquired(0x11) != 0) ? pmurray->pasegThrowAimGadget : pmurray->pasegThrowAim;
        pmurray->velGoal = g_2a2dd0;
        ChooseMurrayThrowTarget(pmurray);
        QW posTarget = pmurray->posThrowTarget;
        SetStepRadTargetDir(pmurray, VectorSub(posTarget, PosLoWorld(pmurray)));
        break;
    }
    case 8:
        pasegNew = (pmurray->pasegThrowGadget != 0 && pmurray->field_0x143C != 0) ? pmurray->pasegThrowGadget : pmurray->pasegThrow;
        pmurray->velGoal = g_2a2dd0;
        break;
    case 9:
        func_001B5D30(pmurray, 0);
        pmurray->Slot90();
        return;
    case 10:
        pasegNew = ((MURRAYSTATEANIMS *)pmurray)->pasegState10;
        pfootsteps = ((MURRAYSTATEANIMS *)pmurray)->footstepsState10;
    blend:
        cAseg = 9;
        ResetRunBlendFootsteps(pfootsteps);
        break;
    case 15:
        pmurray->psoCarry->Add();
        pmurray->psoCarriedMurray = g_2dd5bc;
        CarryThrow_SetState(pmurray->PvCarry(), 0);
        SetSoCnstrForce(pmurray, 1);
        pmurray->Slot35(g_2a2dd0);
        return;
    case 16:
        psm = ((MURRAYSTATEANIMS *)pmurray)->psmState16;
    case 17: case 18:
        SetXfKind(pmurray, pmurray->pxfLinear, 1);
        SetXfKind(pmurray, pmurray->pxfAngular, 1);
        pmurray->velGoal = g_2a2dd0;
        break;
    case 20:
        SetJtPipeState(pmurray->PvPipe(), 0);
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
    RetractAsegaHandle(&pmurray->field_0x1030);
    RetractSmaRef(&pmurray->field_0x1034);
    ApplyAsegToHandle(pasegNew, pmurray, cAseg, &pmurray->field_0x1030, 0.0f, 1.0f);
    func_001F14F8(psm, pmurray, oid, cAseg, fSm, &pmurray->field_0x1034);
    if (pasegNew != 0 || psm != 0) {
        if (pasegNew != 0 && dtLabel == 0.0f) {
            float *pdt = PeaFindAsegLabel(pasegNew, 0x1AC);
            if (pdt != 0)
                dtLabel = *pdt;
        }
        if (dtLabel != 0.0f) {
            ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
            func_00131A90(pasega, g_2dded0.t + dtLabel / pasega->svtLocal);
        }
    }
    pmurray->Slot90();
}
