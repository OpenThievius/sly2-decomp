// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "bentley.h"
#include "gadgetobj.h"
#include "asega.h"
#include "xf.h"
#include "clock.h"
#include "sma.h"
#include "carrythrow.h"
#include "jtpipe.h"
#include "binoc.h"
extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" {
extern QW g_2a2dd0;
struct ALO;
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
struct BENTLEYVIEW;
void ReleaseBentleyGadget(struct BENTLEYVIEW *pbentley);
void SetBentleyGadgetAnim(BENTLEY *pbentley, int gadgets);
void func_00136530(BENTLEY *pbentley, int newState);
void CarryThrow_SetState(CARRYTHROW *pcarry, int state);
struct JT;
int func_001430C8(JT *pjt);
struct JT;
void func_00142868(JT *pjt, int fGlance);
struct RUNBLEND;
void ResetRunBlendFootsteps(RUNBLEND *prunbl);
void SetBinocState(BINOC *binoc, int state);
void RetractAsegaHandle(ASEGA **ppasega);
void RetractSmaRef(SMA **ppsma);
void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
void func_001F14F8(SM *psm, ALO *paloRoot, int oidInitial, int grfapl, int mask, SMA **ppsma);
}

extern "C" void SetBentleyState(BENTLEY *pbentley, int state)
{
    if (state == pbentley->state)
        return;
    switch (pbentley->state) {
    case 0:
        SetXfKind((SO *)pbentley, pbentley->pxfLinear, 2);
        SetXfKind((SO *)pbentley, pbentley->pxfAngular, 2);
        ScheduleJtGlance(pbentley);
        break;
    case 9: case 10: case 11:
        SetXfKind((SO *)pbentley, pbentley->pxfLinear, 2);
        SetXfKind((SO *)pbentley, pbentley->pxfAngular, 2);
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
                SendEmptyMessage((EXPL *)pexpl);
                pexpl->Remove();
            }
        }
        SetJmpBodyState((JMP *)pbentley->PvJmp(), -1, 0);
        break;
    case 3:
        SetAttachSubstate((ATTACH *)pbentley->PvAttach(), -1);
        break;
    case 4:
        SetJtZapState((JTZAP *)pbentley->PvZap(), -1);
        break;
    case 13:
        SetJtPipeState((JTPIPE *)pbentley->PvPipe(), JTPIPES_Nil);
        break;
    case 6: {
        GADGETOBJ *pgadget = (GADGETOBJ *)pbentley->ploGadget;
        if (pgadget != 0) {
            pgadget->SetState(1);
            ReleaseBentleyGadget((struct BENTLEYVIEW *)pbentley);
        }
        SetBentleyGadgetAnim(pbentley, -1);
        break;
    }
    case 8:
        func_00136530(pbentley, -1);
        pbentley->SetPlayable(1);
        break;
    case 1: case 7: {
        ASEGA *pasega = (ASEGA *)pbentley->field_0x1030;
        pbentley->uPhase = pasega->tLocal / pasega->paseg->tLength;
        break;
    }
    case 12:
        CarryThrow_SetState((CARRYTHROW *)pbentley->PvCarry(), CARRYTHROWS_Nil);
        break;
    }
    int stateOld = pbentley->state;
    pbentley->state = state;
    ASEG *pasegNew = 0;
    SM *psm = 0;
    int cAseg = 1;
    int oid = -1;
    int mask = 4;
    float tLocal = 0.0f;
    float svt = 1.0f;
    void *pfootsteps;
    pbentley->tState = g_2dded0.t;
    switch (state) {
    case 0:
        SetXfKind((SO *)pbentley, pbentley->pxfLinear, 1);
        SetXfKind((SO *)pbentley, pbentley->pxfAngular, 1);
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
        mask = func_001430C8(pbentley);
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
        ResetRunBlendFootsteps((RUNBLEND *)pfootsteps);
        break;
    case 4:
        SetBinocState((BINOC *)pbentley->PvBinoc(), BINOCS_Nil);
        break;
    case 5:
        pasegNew = pbentley->pasegBlendA;
        cAseg = 9;
        break;
    case 13:
        SetJtPipeState((JTPIPE *)pbentley->PvPipe(), JTPIPES_Mount);
        return;
    case 6:
        SetBentleyGadgetAnim(pbentley, 0);
        return;
    case 8:
        func_00136530(pbentley, 0);
        return;
    case 9:
        psm = pbentley->field_0x102C;
    case 10: case 11:
        SetXfKind((SO *)pbentley, pbentley->pxfLinear, 1);
        SetXfKind((SO *)pbentley, pbentley->pxfAngular, 1);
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
    RetractAsegaHandle((ASEGA **)&pbentley->field_0x1030);
    RetractSmaRef((SMA **)&pbentley->field_0x1034);
    ApplyAsegToHandle(pasegNew, (ALO *)pbentley, tLocal, svt, cAseg, (ASEGA **)&pbentley->field_0x1030);
    func_001F14F8(psm, (ALO *)pbentley, oid, cAseg, mask, (SMA **)&pbentley->field_0x1034);
    pbentley->Slot90();
}
