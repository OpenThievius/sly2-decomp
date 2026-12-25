// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bentley.h"
#include "gadgetobj.h"
#include "asega.h"
#include "xf.h"
#include "clock.h"
extern "C" {
extern QW g_2a2dd0;
void SetXfKind(void *, XF *, int);
void ScheduleJtGlance(void *);
void SendEmptyMessage(void *);
void SetJmpBodyState(void *, int, int);
void SetAttachSubstate(void *, int);
void SetJtZapState(void *, int);
void SetJtPipeState(void *, int);
void ReleaseBentleyGadget(void *);
void SetBentleyGadgetAnim(void *, int);
void func_00136530(void *, int);
void CarryThrow_SetState(void *, int);
int IsmsFindSmOptional__FP2SM3OID(SM *, int);
int func_001430C8(void *);
void func_00142868(void *, int);
void ResetRunBlendFootsteps(void *);
void SetBinocState(void *, int);
void RetractAsegaHandle(void *);
void RetractSmaRef(void *);
void ApplyAsegToHandle(void *, void *, int, void *, float, float);
void func_001F14F8(void *, void *, int, int, int, void *);
}

/* JT's word at 0x102C, a gap in jt.h: the second state machine of states 9 to 11 (one reader here) */
struct BENTLEYSTATEANIMS {
    u8 unknown_0x0[0x102C];
    /* 0x102C */ SM *field_0x102C;
};

extern "C" void SetBentleyState(BENTLEY *pbentley, int state)
{
    if (state == pbentley->state)
        return;
    switch (pbentley->state) {
    case 0:
        SetXfKind(pbentley, pbentley->pxfLinear, 2);
        SetXfKind(pbentley, pbentley->pxfAngular, 2);
        ScheduleJtGlance(pbentley);
        break;
    case 9: case 10: case 11:
        SetXfKind(pbentley, pbentley->pxfLinear, 2);
        SetXfKind(pbentley, pbentley->pxfAngular, 2);
        break;
    case 2:
        if (pbentley->field_0x108C == 0) {
            LO *pexpl = 0;
            switch (state) {
            case 0: case 1:
                pexpl = pbentley->ploExplosion;
                break;
            case 3:
                switch (pbentley->attachKind) {
                case 1:
                    break;
                case 3: case 4:
                    pexpl = pbentley->ploExplosionAttach;
                    break;
                default:
                    pexpl = pbentley->ploExplosion;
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
        SetJmpBodyState(pbentley->PvJmp(), -1, 0);
        break;
    case 3:
        SetAttachSubstate(pbentley->PvAttach(), -1);
        break;
    case 4:
        SetJtZapState(pbentley->PvZap(), -1);
        break;
    case 13:
        SetJtPipeState(pbentley->PvPipe(), -1);
        break;
    case 6: {
        GADGETOBJ *pgadget = (GADGETOBJ *)pbentley->ploGadget;
        if (pgadget != 0) {
            pgadget->SetState(1);
            ReleaseBentleyGadget(pbentley);
        }
        SetBentleyGadgetAnim(pbentley, -1);
        break;
    }
    case 8: {
        func_00136530(pbentley, -1);
        pbentley->SetPlayable(1);
        break;
    }
    case 1: case 7: {
        ASEGA *pasega = (ASEGA *)pbentley->field_0x1030;
        pbentley->uPhase = pasega->tLocal / pasega->paseg->tLength;
        break;
    }
    case 12:
        CarryThrow_SetState(pbentley->PvCarry(), -1);
        break;
    }
    int stateOld = pbentley->state;
    pbentley->state = state;
    ASEG *pasegNew = 0;
    SM *psm = 0;
    int cAseg = 1;
    int oid = -1;
    int fSm = 4;
    float tLocal = 0.0f;
    float svt = 1.0f;
    void *pfootsteps;
    pbentley->tState = g_2dded0.t;
    switch (state) {
    case 0:
        SetXfKind(pbentley, pbentley->pxfLinear, 1);
        SetXfKind(pbentley, pbentley->pxfAngular, 1);
        if (pbentley->field_0x181C != 0) {
            pasegNew = pbentley->pasegState0;
            cAseg = 9;
        } else {
            psm = pbentley->psm;
            oid = stateOld != 2 ? (stateOld != 7 ? 0x175 : 0x176) : 0x178;
            if (IsmsFindSmOptional__FP2SM3OID(psm, oid) < 0)
                oid = -1;
        }
        pbentley->velGoal = g_2a2dd0;
        fSm = func_001430C8(pbentley);
        func_00142868(pbentley, 1);
        break;
    case 1:
        pasegNew = pbentley->pasegRunState1;
        pfootsteps = pbentley->PvBlendState1();
        goto blend;
    case 7:
        pasegNew = pbentley->pasegRunState7;
        pfootsteps = pbentley->PvBlendState7();
    blend:
        cAseg = 9;
        tLocal = pbentley->uPhase * pasegNew->tLength;
        ResetRunBlendFootsteps(pfootsteps);
        break;
    case 4:
        SetBinocState(pbentley->PvBinoc(), -1);
        break;
    case 5:
        pasegNew = pbentley->pasegBlendA;
        cAseg = 9;
        break;
    case 13:
        SetJtPipeState(pbentley->PvPipe(), 0);
        return;
    case 6:
        SetBentleyGadgetAnim(pbentley, 0);
        return;
    case 8:
        func_00136530(pbentley, 0);
        return;
    case 9:
        psm = ((BENTLEYSTATEANIMS *)pbentley)->field_0x102C;
    case 10: case 11:
        SetXfKind(pbentley, pbentley->pxfLinear, 1);
        SetXfKind(pbentley, pbentley->pxfAngular, 1);
        pbentley->velGoal = g_2a2dd0;
        break;
    case 12:
        return;
    case 14:
        pasegNew = pbentley->pasegState14;
        if (pasegNew == 0) {
            pasegNew = pbentley->pasegRunState1Second;
            svt = 1.5f;
        }
        cAseg = 9;
        break;
    }
    RetractAsegaHandle(&pbentley->field_0x1030);
    RetractSmaRef(&pbentley->field_0x1034);
    ApplyAsegToHandle(pasegNew, pbentley, cAseg, &pbentley->field_0x1030, tLocal, svt);
    func_001F14F8(psm, pbentley, oid, cAseg, fSm, &pbentley->field_0x1034);
    pbentley->Slot90();
}
