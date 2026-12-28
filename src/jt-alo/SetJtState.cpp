// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sly.h"
#include "asega.h"
#include "clock.h"
#include "joy.h"
#include "stepguard.h"
#include "xa.h"
#include "sw.h"
#include "tn.h"
#include "jobmgr.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "carrythrow.h"
#include "jtpipe.h"
#include "binoc.h"
struct JTZAP;
struct RUNBLEND;
struct ATTACH;
struct ORBIT;
struct JMP;
struct EXPL;

/* SetJtState: leave the old state (jts), enter the new one, set the substate, stamp the times, set the lookats, start the state's
   sound and apply its animation (an ASEG or a state machine). */

enum OID { OID_NIL = -1 };
struct EFFECT { QW mat[3]; QW pos; };

/* the object of a hang or jtcs state (SLY::ploJtcs), as SetJtState reads it */
struct HANGTARGET : LO {
    u8 unknown_0x50[0xB0];
    /* 0x100 */ TN *ptn;      /* the tunnel the player is put into */
    u8 unknown_0x104[0x20];
    /* 0x124 */ s32 sideHang; /* which way the player hangs: 2 reversed, 1 forward, 0 the way nearer the stick */
    u8 unknown_0x128[0x4];
    /* 0x12C */ s32 sfx;      /* the sound of grabbing it */
};

/* the object of state 0x15 (SLY::field_0x1F18), as SetJtState reads it */
struct SPIREOBJ : LO {
    u8 unknown_0x50[0xC0];
    /* 0x110 */ TN *ptn;
};

void RemoveSoXa(SO *pso, XA *pxa);
void FreeSwXaList(SW *psw, XA *pxa);
int IsmsFindSmOptional(SM *psm, OID oid);
void GetJtHangHeading(JT *pjt, float *prad);
float RadNormalize(float rad);
void CalculateJtHangAccel(JT *pjt);
void ChooseJtRushTarget(JT *pjt);
void ChooseJtSmashTarget(JT *pjt);
void FixStepAngularVelocity(STEP *pstep);
float TFindAsegLabel(ASEG *paseg, OID oid);

extern "C" void SetXfKind(SO *pso, XF *pxf, int kind);
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" void SubscribeLoObject(BASIC *plo, BASIC *ploTarget);
extern "C" {
QW ComputePolarOffset(float rad, float sXY, float sZ);
struct LO;
s128 PosLoWorld(LO *plo);
void SetJtJtcs(SLY *psly, int jtcs);
void ScheduleJtGlance(JT *pjt);
struct AMB;
AMB *NewEmitter(s32 sfxid);
void SetAmbVolume(AMB *pamb, float volume);
void SetAmbRange(AMB *pamb, float lmMin, float lmMax);
void SetAmbPos(AMB *pamb, QW pos);
void SendEmptyMessage(EXPL *target);
void SetJmpBodyState(JMP *pjmp, int jmpbs, void *param);
struct BASIC;
void UnsubscribeLoObject(BASIC *plo, BASIC *ploTarget);
struct BASIC;
void RemoveXfAct(JT *pjt, void *pxf, void *pact);
void InsertXfAct(JT *pjt, void *pxf, void *pact);
void SetJtOverrideTn(JT *pjt, struct TN *ptnNew);
void SetJtZapState(JTZAP *pzap, int state);
void bevy_player_p25_1375d0(ORBIT *porbit, int side);
int bevy_player_p25_1374f0(ORBIT *porbit);
void SetAttachSubstate(ATTACH *pattach, int substate);
void SetJtPipeState(JTPIPE *ppipe, int state);
void ShowSoGeom(JT *pjt, int arg);
s32 FAsegaGone(ASEGA *asega);
void NotifyGuardDropped(STEPGUARD *guard);
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
void CarryThrow_SetState(CARRYTHROW *pcarry, int state);
struct SO;
void SetSoCnstrForce(SO *pso, int cnstr);
int func_001430C8(JT *pjt);
void SetJtGlance(JT *pjt, int f);
void ResetRunBlendFootsteps(RUNBLEND *prunbl);
QW PosJtHangGrip(JT *pjt);
void UpdateJtHangPose(SLY *sly);
struct STEP;
void SetStepRadTarget(STEP *pstep, float rad);
void SetBinocState(BINOC *binoc, int state);
void bevy_player_p13_18df50(JT *self, s32 value);
int FGadgetAcquired(int gadget);
void func_0018E1E0(JT *pjt);
extern "C" void SetStepRadTargetDir(STEP *pstep, QW delta);
void PredictAsegEffect(ASEG *paseg, JT *pjt, XF *arg2, XF *arg3, float t, float svt, EFFECT *peffect, int arg7);
void Spire_FindClosestPoint(LO *pspire, QW pos, int arg2, void *presult, int arg4, int arg5);
void ReblendAsegbl(ASEGBL *pasegbl);
void SetJtLookats(JT *self, s32 grfLookat);
void RetractAsega(LO *pasega);
void RetractSma(LO *psma);
void ApplyAseg(ASEG *paseg, JT *pjt, float t, float svt, int grfapl, void *phandle);
LO *PsmaApplySmEx(SM *psm, JT *pjt, int oid, int grfapl, int grfsmt);
extern QW g_2a2dd0;
extern JOBMGR g_jobmgr;
extern SW g_sw;
extern float D_002BF3E0;
extern float D_002BF3E4;
extern float D_002BF3E8;
extern float D_002BF358;
extern float D_002BF35C;
}

static inline void ClearVectorXyz(QW *pqw)
{
    VECTOR *pv = (VECTOR *)pqw;
    pv->z = 0.0f;
    pv->y = 0.0f;
    pv->x = 0.0f;
}

extern "C" void SetJtState(SLY *psly, int jtsNew, int jtbsNew)
{
    float radHeading;
    LO *pexpl;
    int sid = -1;
    ASEG *paseg = 0;
    int grfLookats = 0;
    int oid = -1;
    int grfapl = 1;
    float t = 0.0f;
    float svt = 1.0f;
    SM *psm = 0;
    int grfsmt = 0xFFFC;
    int fKeepAnim = 0;

    if (psly->jts == jtsNew) {
        if (psly->field_0x18D0 == jtbsNew) {
            return;
        }
    } else {
        if (jtsNew == 2) {
            switch (psly->jts) {
            case 3:
            case 0x16:
                psly->field_0x37C = psly->ploJtcs;
                break;
            case 8:
                psly->field_0x37C = psly->field_0xF5C;
                break;
            case 0x15:
                psly->field_0x37C = psly->field_0x1F18;
                break;
            default:
                psly->field_0x37C = 0;
                break;
            }
        }

        switch (psly->jts) {
        case 2: {
            switch (jtsNew) {
            case 3:
            case 8:
            case 0x12:
                break;
            case 7:
                if (psly->attachKind == 1) {
                    break;
                }
            default: {
                void *pemitter = NewEmitter(0x3D);
                SetEmitterUnpositioned((AMB *)pemitter, psly);
                SetAmbVolume((AMB *)pemitter, 0.7f);
                SetAmbRange((AMB *)pemitter, 500.0f, 1000.0f);
                break;
            }
            }
            if (psly->jtcs == 0 && jtsNew != 8 && jtsNew != 3 && jtsNew != 0x16) {
                SetJtJtcs(psly, -1);
            }
            if (psly->field_0x108C == 0) {
                pexpl = 0;
                switch (jtsNew) {
                case 7:
                    switch (psly->attachKind) {
                    case 1:
                        break;
                    case 3:
                    case 4:
                        pexpl = psly->field_0x1AAC;
                        break;
                    default:
                        pexpl = psly->field_0x1AA8;
                        break;
                    }
                    break;
                case 0:
                case 1:
                case 5:
                case 9:
                case 0x18:
                    pexpl = psly->field_0x1AA8;
                    break;
                }
                if (pexpl != 0) {
                    pexpl->Add();
                    SendEmptyMessage((EXPL *)pexpl);
                    pexpl->Remove();
                }
            }
            SetJmpBodyState((JMP *)psly->PvJmp(), -1, 0);
            break;
        }
        case 3: {
            psly->ploJtcs->HandleSpliceEvent(6, 0, 0, 0, 0);
            UnsubscribeLoObject(psly->ploJtcs, psly);
            SetJtJtcs(psly, -1);
            RemoveXfAct(psly, psly->pxfCane, psly->field_0x1A00);
            XA *pxa = (XA *)psly->phangbody;
            if (pxa != 0) {
                RemoveSoXa(psly->phangbody->pso, pxa);
                FreeSwXaList(&g_sw, (XA *)psly->phangbody);
                psly->phangbody = 0;
            }
            SetJtOverrideTn(psly, 0);
            break;
        }
        case 8: {
            SetJtPipeState((JTPIPE *)psly->PvPipe(), JTPIPES_Nil);
            int jtcs = -1;
            if (jtsNew == 2 && psly->apasegHide[1] != 0) {
                jtcs = 0xB;
            }
            SetJtJtcs(psly, jtcs);
            break;
        }
        case 7:
            SetAttachSubstate((ATTACH *)psly->PvAttach(), -1);
            break;
        case 4:
            SetJtZapState((JTZAP *)psly->PvZap(), -1);
            break;
        case 0x17:
            CarryThrow_SetState((CARRYTHROW *)psly->PvCarry(), CARRYTHROWS_Nil);
            break;
        case 6:
            bevy_player_p25_1375d0((ORBIT *)psly->PvPart1FF0(), -1);
            break;
        case 9:
            psly->ptarget = 0;
            ShowSoGeom(psly, psly->field_0x1A90);
            break;
        case 0:
            SetXfKind(psly, psly->pxfLinear, 2);
            SetXfKind(psly, psly->pxfAngular, 2);
            switch (psly->jtcs) {
            case 6:
                SetJtJtcs(psly, 4);
                break;
            case 7:
                SetJtJtcs(psly, 5);
                break;
            case 8:
            case 9:
                SetJtJtcs(psly, -1);
                break;
            case 0xC:
                if (jtbsNew != 6) {
                    SetJtJtcs(psly, 0xE);
                }
                break;
            case 0xD:
                if (jtbsNew != 7) {
                    SetJtJtcs(psly, 0xF);
                }
                break;
            }
            ScheduleJtGlance(psly);
            break;
        case 0xB:
            psly->fFocusBusy &= ~2;
            break;
        case 1:
        case 10:
        case 12: {
            ASEGA *pasega = (ASEGA *)psly->field_0x1030;
            psly->uPhase = pasega->tLocal / pasega->paseg->tLength;
            break;
        }
        case 0x10:
            if (psly->field_0x1030 != 0 && !FAsegaGone((ASEGA *)psly->field_0x1030)) {
                NotifyGuardDropped(psly->field_0x10DC);
            }
            psly->field_0x1D2C = 0;
            psly->fFocusBusy &= ~4;
            break;
        case 0x12:
        case 0x13:
        case 0x14:
            SetXfKind(psly, psly->pxfLinear, 2);
            SetXfKind(psly, psly->pxfAngular, 2);
            break;
        case 0x15:
            SetSoCnstrForce(psly, 0);
            psly->field_0x1F18->HandleSpliceEvent(6, 0, 0, 0, 0);
            if (psly->ptn == ((SPIREOBJ *)psly->field_0x1F18)->ptn) {
                SetJtOverrideTn(psly, 0);
            }
            psly->field_0x1F18 = 0;
            break;
        case 0x16:
            SetSoCnstrForce(psly, 0);
            psly->ploJtcs->HandleSpliceEvent(6, 0, 0, 0, 0);
            UnsubscribeLoObject(psly->ploJtcs, psly);
            psly->ploJtcs = 0;
            SetJtOverrideTn(psly, 0);
            break;
        case 0x11:
            psly->field_0x1D30 = 0;
            bevy_camera_follow_activity(&g_jobmgr, 0x38, psly);
            break;
        case 0x18:
            psly->field_0x200 = 1.0f;
            psly->pjoy->radStick = psly->radHeading;
            break;
        case 0xD:
            psly->ptarget = 0;
            break;
        }

        switch (jtsNew) {
        case 0: {
            int jts;
            psm = psly->psm;
            SetXfKind(psly, psly->pxfLinear, 1);
            SetXfKind(psly, psly->pxfAngular, 1);
            jts = psly->jts;
            psly->field_0x1514 = 0;
            switch (jts) {
            case 10:
                oid = 0x177;
                break;
            case 2: {
                int fHigh = psly->field_0x18F0;
                if (fHigh == -1) {
                    QW pos = PosLoWorld(psly);
                    fHigh = D_002BF3E0 < psly->field_0x2FC - LaneZInGeneralRegister(pos);
                }
                oid = (fHigh == 1) ? 0x179 : 0x178;
                break;
            }
            case 12:
                oid = 0x176;
                break;
            default:
                oid = 0x175;
                break;
            }
            if (IsmsFindSmOptional(psm, (OID)oid) < 0) {
                oid = -1;
            }
            grfsmt = func_001430C8(psly);
            ClearVectorXyz(&psly->velGoal);
            if (psly->asweep[2].pasegbl != 0 && psly->asweep[3].pasegbl != 0) {
                switch (psly->jtcs) {
                case 4:
                    SetJtJtcs(psly, 6);
                    break;
                case 5:
                    SetJtJtcs(psly, 7);
                    break;
                }
            }
            grfLookats = 0x1F;
            SetJtGlance(psly, 1);
            break;
        }
        case 1:
            paseg = psly->field_0x1324;
            grfapl = 9;
            t = psly->uPhase * paseg->tLength;
            ResetRunBlendFootsteps((RUNBLEND *)psly->PvPart1320());
            break;
        case 6: {
            void *part = psly->PvPart1FF0();
            fKeepAnim = 1;
            bevy_player_p25_1375d0((ORBIT *)part, bevy_player_p25_1374f0((ORBIT *)part));
            break;
        }
        case 3: {
            int sideHang;
            psly->jthsStick = -1;
            psly->uSwing = 1.0f;
            psly->uSwingForward = 1.0f;
            psly->tHangStick = g_2dded0.t;
            svt = 0.0f;
            paseg = (ASEG *)psly->pasegblSwing;
            ClearVectorXyz((QW *)((char *)psly->field_0x1A00 + 0x20));
            t = 0.5f;
            InsertXfAct(psly, psly->pxfCane, psly->field_0x1A00);
            {
                QW posGrip = PosLoWorld((LO *)psly->apartHide[1]);
                psly->posHangOffset = VectorSub(posGrip, PosJtHangGrip(psly));
            }
            UpdateJtHangPose(psly);
            psly->ploJtcs->HandleSpliceEvent(5, 0, 0, 0, 0);
            SubscribeLoObject(psly->ploJtcs, psly);
            GetJtHangHeading(psly, &radHeading);
            {
                float radReverse = RadNormalize(radHeading + 3.1415927f);
                sideHang = 1;
                if (psly->ploJtcs != 0) {
                    sideHang = ((HANGTARGET *)psly->ploJtcs)->sideHang;
                }
                switch (sideHang) {
                case 2:
                    SetStepRadTarget(psly, radReverse);
                    psly->fHangReverse = 1;
                    break;
                case 1:
                    SetStepRadTarget(psly, radHeading);
                    psly->fHangReverse = 0;
                    break;
                case 0:
                    if (__builtin_fabsf(RadNormalize(radHeading - psly->pjoy->radStick)) < 1.5707964f) {
                        SetStepRadTarget(psly, radHeading);
                        psly->fHangReverse = 0;
                    } else {
                        SetStepRadTarget(psly, radReverse);
                        psly->fHangReverse = 1;
                    }
                    break;
                }
            }
            sid = ((HANGTARGET *)psly->ploJtcs)->sfx;
            SetJtJtcs(psly, 1);
            ClearVectorXyz(&psly->velGoal);
            CalculateJtHangAccel(psly);
            SetJtOverrideTn(psly, ((HANGTARGET *)psly->ploJtcs)->ptn);
            break;
        }
        case 8:
            SetJtPipeState((JTPIPE *)psly->PvPipe(), JTPIPES_Mount);
            fKeepAnim = 1;
            break;
        case 4:
            SetBinocState((BINOC *)psly->PvBinoc(), BINOCS_Nil);
            bevy_player_p13_18df50(psly, 0);
            break;
        case 7: {
            int kind = psly->attachKind;
            if (kind < 5) {
                grfLookats = (kind < 3) ? 0 : 7;
            }
            break;
        }
        case 0x17:
            fKeepAnim = 1;
            break;
        case 9:
            SetJtJtcs(psly, -1);
            ChooseJtRushTarget(psly);
            paseg = psly->field_0x1A7C;
            break;
        case 13:
            SetJtJtcs(psly, -1);
            ClearVectorXyz(&psly->velGoal);
            ChooseJtSmashTarget(psly);
            paseg = psly->field_0x1A80;
            psly->tJtcsNext = g_2dded0.t + D_002BF3E4;
            break;
        case 14:
            SetJtJtcs(psly, -1);
            ClearVectorXyz(&psly->velGoal);
            paseg = psly->pasegThrow;
            break;
        case 10:
            paseg = (ASEG *)psly->field_0x1BC0;
            grfapl = 9;
            t = psly->uPhase * paseg->tLength;
            psly->field_0x1038 = -1;
            break;
        case 11:
            paseg = psly->pasegLook;
            psly->velGoal = g_2a2dd0;
            psly->fFocusBusy |= 2;
            grfLookats = 100;
            psly->field_0x1BD4 = 0;
            break;
        case 12:
            paseg = psly->pasegRunC;
            grfapl = 9;
            t = psly->uPhase * paseg->tLength;
            ResetRunBlendFootsteps((RUNBLEND *)psly->PvPart1C30());
            break;
        case 0x10:
            psly->fFocusBusy |= 4;
            if (FGadgetAcquired(0x1C)) {
                paseg = psly->field_0x2050;
                func_0018E1E0(psly);
                MATRIX3Q *pmat = &psly->matHeading;
                psly->Slot35(TransformVector(VectorScaleX(psly->velGoal, VectorHolderFromFloat(-1.0f).m_q), pmat->row[0], pmat->row[1], pmat->row[2]));
                FixStepAngularVelocity(psly);
            } else {
                EFFECT effect;
                MATRIX3Q *pmat;
                paseg = (ASEG *)psly->field_0x1D1C;
                {
                    QW posTarget = PosLoWorld(psly->field_0x10DC);
                    {
                        QW dir = VectorSub(posTarget, PosLoWorld(psly));
                        SetStepRadTargetDir(psly, VectorScaleX(dir, VectorHolderFromFloat(-1.0f).m_q));
                    }
                }
                FixStepAngularVelocity(psly);
                float tLabel = TFindAsegLabel(paseg, (OID)0x173);
                PredictAsegEffect(paseg, psly, ((SO *)psly->apartHide[1])->pxfRoot, psly->pxfRoot, tLabel, 0.0f, &effect, 0);
                tLabel = tLabel / paseg->svtMaster;
                {
                    QW posT = PosLoWorld(psly->field_0x10DC);
                    QW posPred;
                    {
                        VectorHolder scale = VectorHolderMoveFloat(tLabel);
                        posPred = ScaleAddXScaleFirst(posT, psly->field_0x10DC->GetVelocityVec(), scale.m_q);
                    }
                    pmat = &psly->matHeading;
                    posPred = VectorSub(posPred, TransformVector(effect.pos, pmat->row[0], pmat->row[1], pmat->row[2]));
                    psly->velGoal = ScaleByReciprocalX(VectorSub(posPred, PosLoWorld(psly)), VectorHolderMoveFloat(tLabel).m_q);
                }
                ((VECTOR *)&psly->velGoal)->z = 0.0f;
                psly->Slot35(psly->velGoal);
            }
            break;
        case 0x12:
            psm = psly->field_0x102C;
            SetXfKind(psly, psly->pxfLinear, 1);
            SetXfKind(psly, psly->pxfAngular, 1);
            ClearVectorXyz(&psly->velGoal);
            SetJtJtcs(psly, -1);
        case 0x13:
            SetXfKind(psly, psly->pxfLinear, 1);
            SetXfKind(psly, psly->pxfAngular, 1);
            ClearVectorXyz(&psly->velGoal);
            SetJtJtcs(psly, -1);
            break;
        case 0x14:
            SetXfKind(psly, psly->pxfLinear, 2);
            SetXfKind(psly, psly->pxfAngular, 2);
            ClearVectorXyz(&psly->velGoal);
            SetJtJtcs(psly, -1);
            break;
        case 0x11:
            paseg = psly->field_0x1D34;
            grfapl = 9;
            bevy_camera_follow_activity(&g_jobmgr, 0x37, psly);
            break;
        case 0x15:
            Spire_FindClosestPoint(psly->field_0x1F18, PosLoWorld(psly), 0, &psly->ifaceSurface, 0, 0);
            SetSoCnstrForce(psly, 1);
            psly->Slot35(g_2a2dd0);
            psly->Slot36(g_2a2dd0);
            ClearVectorXyz(&psly->velGoal);
            psly->field_0x1F18->HandleSpliceEvent(5, 0, 0, 0, 0);
            if (((SPIREOBJ *)psly->field_0x1F18)->ptn != 0) {
                SetJtOverrideTn(psly, ((SPIREOBJ *)psly->field_0x1F18)->ptn);
            }
            break;
        case 0x16:
            paseg = (ASEG *)psly->field_0x1F90;
            grfapl = 9;
            SetJtJtcs(psly, -1);
            SetSoCnstrForce(psly, 1);
            psly->Slot35(g_2a2dd0);
            psly->Slot36(g_2a2dd0);
            ClearVectorXyz(&psly->velGoal);
            psly->ploJtcs->HandleSpliceEvent(5, 0, 0, 0, 0);
            SubscribeLoObject(psly->ploJtcs, psly);
            SetJtOverrideTn(psly, ((HANGTARGET *)psly->ploJtcs)->ptn);
            break;
        case 0x18: {
            float zero = 0.0f;
            grfapl = 9;
            grfLookats = 0x18;
            psly->field_0x202C = zero;
            psly->field_0x2014 = zero;
            psly->field_0x2020 = 1.0f;
            ReblendAsegbl((ASEGBL *)psly->field_0x2038);
            paseg = (ASEG *)psly->field_0x2038;
            SetStepRadTarget(psly, psly->pjoy->radStick);
            {
            QW vel = ComputePolarOffset(psly->radHeading, D_002BF3E8, zero);
            psly->Slot35(vel);
            }
            ClearVectorXyz(&psly->velGoal);
            break;
        }
        }
    }

    if (psly->field_0x18D0 != jtbsNew) {
        switch (jtbsNew) {
        case -1:
            break;
        case 0:
        case 1:
        case 2: {
            ASEGA *pasega = (ASEGA *)psly->field_0x1030;
            if (pasega != 0 && pasega->paseg == (ASEG *)psly->pasegblSwing) {
                fKeepAnim = 1;
            } else {
                paseg = (ASEG *)psly->pasegblSwing;
                svt = 0.0f;
                t = paseg->tLength * 0.5f;
            }
            break;
        }
        case 3:
            psm = psly->field_0x1950;
            break;
        case 4:
            psm = psly->field_0x1BC4;
            ClearVectorXyz(&psly->velGoal);
            break;
        case 5:
            paseg = (ASEG *)psly->field_0x14D0;
            psly->field_0x1038 = -1;
            ClearVectorXyz(&psly->velGoal);
            grfapl = 9;
            break;
        case 6:
            SetJtJtcs(psly, -1);
            paseg = psly->apasegJtcs[10];
            ClearVectorXyz(&psly->velGoal);
            psly->field_0x18E8 = 0;
            psly->field_0x18E4 = 0;
            break;
        case 7:
            SetJtJtcs(psly, -1);
            paseg = psly->apasegJtcs[11];
            ClearVectorXyz(&psly->velGoal);
            psly->field_0x18E8 = 0;
            psly->field_0x18E4 = 0;
            break;
        case 8:
        case 9:
            if (jtbsNew == 8) {
                paseg = psly->apasegJtcs[12];
            } else {
                paseg = psly->field_0x1FE8;
            }
            psly->field_0x18E4 = 0;
            ClearVectorXyz(&psly->velGoal);
            break;
        case 10:
            psm = psly->field_0x1F14;
            break;
        case 11:
            paseg = (ASEG *)psly->field_0x1F10;
            grfapl = 9;
            break;
        case 12:
            grfLookats = 0x18;
            psly->field_0x200 = D_002BF358;
            break;
        case 13:
            fKeepAnim = 1;
            grfLookats = 0x18;
            psly->field_0x200 = D_002BF35C;
            break;
        }
    }

    if (jtsNew != psly->jts) {
        psly->jts = jtsNew;
        psly->tJts = g_2dded0.t;
    }
    if (jtbsNew != psly->field_0x18D0) {
        psly->field_0x18D0 = jtbsNew;
        psly->field_0x18D4 = g_2dded0.t;
    }
    psly->Slot90();
    SetJtLookats(psly, grfLookats);
    if (sid != -1) {
        void *pemitter = NewEmitter(sid);
        SetEmitterUnpositioned((AMB *)pemitter, 0);
        SetAmbPos((AMB *)pemitter, PosLoWorld(psly));
    }
    if (!fKeepAnim) {
        if (psly->field_0x1030 != 0) {
            RetractAsega((LO *)psly->field_0x1030);
            ((LO *)psly->field_0x1030)->Slot2();
            psly->field_0x1030 = 0;
        } else if (psly->field_0x1034 != 0) {
            RetractSma((LO *)psly->field_0x1034);
            ((LO *)psly->field_0x1034)->Slot2();
            psly->field_0x1034 = 0;
        }
        if (paseg != 0) {
            ApplyAseg(paseg, psly, t, svt, grfapl, &psly->field_0x1030);
            ((LO *)psly->field_0x1030)->OnAdd();
        } else if (psm != 0) {
            LO *psma = PsmaApplySmEx(psm, psly, oid, grfapl, grfsmt);
            psly->field_0x1034 = psma;
            psma->OnAdd();
        }
    }
}
