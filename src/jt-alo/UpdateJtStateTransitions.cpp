// SPDX-License-Identifier: GPL-3.0-or-later
// Sly's state machine: each pass leaves the current state when its input or timer says so, until the state settles.
#include "sly2.h"
#include "sly.h"
#include "joy.h"
#include "asega.h"
#include "clock.h"
#include "crv.h"
#include "matrix3q.h"
#include "phys.h"
#include "xp.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorquad.h"
struct JTZAP;
struct JTHOLDER;
struct JTPIPE;
struct JMP;
struct ATTACH;
struct CARRYTHROW;

/* the object of the jtcs state (SLY::ploJtcs); what it is attached to is a CRV or another LO */
struct JTCSOBJ : LO {
    u8 unknown_0x50[0xE8];
    /* 0x138 */ LO *ploAnchor;
};

extern "C" {
extern const float D_FLT_002BF354;
extern const float D_FLT_002BF360;
extern const float D_FLT_002BF364;
extern QW D_002BF370;
extern QW g_2a2da0;
extern QW g_2a2dc0;
void CarryThrow_Update(CARRYTHROW *pcarry);
void ClearVjoyPresses(JOY *, int);
struct LO;
QW ConvertAloPos(LO *from, LO *to, QW position);
s32 FAsegaGone(ASEGA *asega);
int FAttachGroundTarget(ATTACH *pattach, int arg1, int arg2);
s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
QW FCalculateMuzzleVelocity__FP6VECTORT0fT0P2SO(QW, QW, float, QW);
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
int FJtInFocusRange(JT *, int);
s32 FSmaRetracted(SMA *psma);
int GetJtPower(JT *);
void GetPathPosFromS(struct CRV *pcrv, QW *ppos, QW *pnormTangent, f32 s);
unsigned GrfbtnJtGadget(JT *, int);
s32 GrfbtnVjoyPressedWithin(JOY *pjoy, u32 grfbtn, f32 dtWithin);
MATRIX3Q LoadRotateMatrixRad(QW, float);
MATRIX4 *PmatLoWorld(LO *plo);
struct LO;
s128 PosLoWorld(LO *plo);
f32 SMaxCrv(struct CRV *crv);
void SeekAsega(ASEGA *, int, float, float);
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
void SetJtState(SLY *psly, int jtsNew, int jtbsNew);
void StartBinoc(BINOC *binoc, int mode, void *so, void *blot);
float TFindAsegLabel__FP4ASEG3OID(ASEG *, int);
void UpdateAttachInput(ATTACH *pattach);
void UpdateJmpBodyState(JMP *pjmp);
void UpdateJtActivePipe(JTPIPE *ppipe);
void UpdateZap(JTZAP *zap);
void bevy_player_p25_1371c8(JTHOLDER *pholder);
}

extern "C" void UpdateJtStateTransitions(SLY *psly)
{
    int jtsStart;
    int jtssStart;
    do {
        jtssStart = psly->field_0x18D0;
        jtsStart = psly->jts;
        switch (jtsStart) {
        case 7:
            switch (psly->attachKind) {
            case 1:
            case 3:
            case 4:
            case 12:
                break;
            default:
                goto CheckFall;
            }
            break;
        case 0: case 1: case 5: case 10: case 11: case 12: case 23: case 24:
            if ((psly->jtcs == 8 || psly->jtcs == 9) && !psly->field_0x18E4)
                break;
        CheckFall:
            if (g_2dded0.t - psly->tJump > 0.1f)
                SetJmpState((JMP *)psly->PvJmp(), 0, 0, 0);
            break;
        case 2: case 3: case 4: case 6: case 8: case 9: case 13: case 14: case 15: case 16: case 17:
        case 18: case 19: case 20: case 21: case 22:
            break;
        default:
            continue;
        }

        switch (psly->jts) {
        case 2:
            UpdateJmpBodyState((JMP *)psly->PvJmp());
            if (psly->field_0x1D30) {
                SetJtState(psly, 0x11, -1);
            } else if (psly->FCanUseGadget(2)) {
                if (FButtonPressedWithin(psly->pjoy, 0x80, 0.0f))
                    SetJtState(psly, 0xD, -1);
                else if (FButtonPressedWithin(psly->pjoy, 0x10, 0.0f))
                    SetJtState(psly, 0xE, -1);
            }
            break;
        case 7:
            UpdateAttachInput((ATTACH *)psly->PvAttach());
            break;
        case 4:
            UpdateZap((JTZAP *)psly->PvZap());
            break;
        case 23:
            CarryThrow_Update((CARRYTHROW *)psly->PvCarry());
            break;
        case 6:
            bevy_player_p25_1371c8((JTHOLDER *)psly->PvPart1FF0());
            break;
        case 8:
            UpdateJtActivePipe((JTPIPE *)psly->PvPipe());
            break;
        case 0: case 1: case 10: case 12:
            if (psly->field_0x1D30) {
                SetJtState(psly, 0x11, -1);
            } else if ((psly->jtcs != 8 && psly->jtcs != 9) || psly->field_0x18E4) {
                if (FButtonPressedWithin(psly->pjoy, 0x40, 0.1f)) {
                    SetJmpState((JMP *)psly->PvJmp(), 1, 0, 0);
                } else if (!(psly->pjoy->grfbtn & JOYBTN_R1) && FJtInFocusRange(psly, 0)) {
                    SetJtState(psly, 5, 4);
                } else if (GrfbtnVjoyPressedWithin(psly->pjoy, 0x400, 0.15f) && psly->FCanUseGadget(3)) {
                    ClearVjoyPresses(psly->pjoy, 0x400);
                    StartBinoc((BINOC *)psly->PvBinoc(), 0, 0, 0);
                } else if (psly->focusKind == 3 && FButtonPressedWithin(psly->pjoy, 0x20, 0.15f)) {
                    SetJtState(psly, 0xB, -1);
                } else if (FButtonPressedWithin(psly->pjoy, 0x20, 0.2f)) {
                    FAttachGroundTarget((ATTACH *)psly->PvAttach(), 0xFFFF, 0);
                } else {
                    float uStick = psly->pjoy->uStick;
                    if (psly->jts == 0 ? uStick > 0.1f : uStick > 0.0f) {
                        if (psly->pjoy->grfbtn & JOYBTN_R1)
                            SetJtState(psly, 1, -1);
                        else if (psly->focusKind == 3)
                            SetJtState(psly, 0xA, -1);
                        else
                            SetJtState(psly, 0xC, -1);
                    } else {
                        SetJtState(psly, 0, -1);
                    }
                }
            }
            break;
        case 24:
            if (psly->field_0x1D30) {
                SetJtState(psly, 0x11, -1);
            } else if ((float)GetJtPower(psly) <= 0.0f) {
                SetJtState(psly, 0, -1);
            } else if (FButtonPressedWithin(psly->pjoy, 0x40, 0.1f)) {
                SetJmpState((JMP *)psly->PvJmp(), 1, 0, 0);
            } else if (psly->pjoy->grfbtn & GrfbtnJtGadget(psly, 0x19)) {
                if (psly->field_0x18D0 == 0xD) {
                    int fBackward = LaneX(DotProduct(psly->GetVelocityVec(), *(QW *)PmatLoWorld(psly))) < D_FLT_002BF354;
                    if (fBackward)
                        SetJtState(psly, 0, -1);
                }
            } else {
                SetJtState(psly, 0, -1);
            }
            break;
        case 5:
            if (psly->field_0x1D30) {
                SetJtState(psly, 0x11, -1);
            } else if (psly->field_0x18D0 < 6 || psly->field_0x18D0 > 9) {
                if ((psly->pjoy->grfbtn & JOYBTN_R1) || !FJtInFocusRange(psly, 1)) {
                    SetJtState(psly, 0, -1);
                } else if (FButtonPressedWithin(psly->pjoy, 0x40, 0.1f)) {
                    SetJmpState((JMP *)psly->PvJmp(), 1, 0, 0);
                } else if (GrfbtnVjoyPressedWithin(psly->pjoy, 0x400, 0.15f) && psly->FCanUseGadget(3)) {
                    ClearVjoyPresses(psly->pjoy, 0x400);
                    StartBinoc((BINOC *)psly->PvBinoc(), 0, 0, 0);
                } else if (FButtonPressedWithin(psly->pjoy, 0x20, 0.2f)) {
                    FAttachGroundTarget((ATTACH *)psly->PvAttach(), 0xFFFF, 0);
                } else if (psly->pjoy->uStick > 0.0f) {
                    SetJtState(psly, 5, 5);
                } else {
                    SetJtState(psly, 5, 4);
                }
            }
            break;
        case 3:
            if (g_2dded0.t - psly->tJts > 0.25f && FButtonPressedWithin(psly->pjoy, 0x40, 0.25f))
                SetJmpState((JMP *)psly->PvJmp(), 2, 0, 0);
            break;
        case 13:
            if (FAsegaGone((ASEGA *)psly->field_0x1030))
                SetJmpState((JMP *)psly->PvJmp(), 0xB, 0, 0);
            else if (psly->psoSurface && ((XP *)psly->psoSurface)->vecNormal.z > 0.7f && g_2dded0.t - psly->tJts > 0.4f)
                SetJtState(psly, 0, -1);
            break;
        case 14:
            if (FAsegaGone((ASEGA *)psly->field_0x1030)) {
                SetJtState(psly, 0, -1);
            } else if (psly->psoSurface && ((XP *)psly->psoSurface)->vecNormal.z > 0.7f && g_2dded0.t - psly->tJts > 0.4f) {
                float tLabel = TFindAsegLabel__FP4ASEG3OID(psly->pasegThrow, 0x16D);
                ASEGA *pasega = (ASEGA *)psly->field_0x1030;
                if (pasega->tLocal < tLabel)
                    SeekAsega(pasega, 0, tLabel, pasega->svtLocal);
            }
            break;
        case 16:
            if (!psly->field_0x1030 || FAsegaGone((ASEGA *)psly->field_0x1030))
                SetJtState(psly, 0, -1);
            break;
        case 19:
            if (psly->field_0x1030 && FAsegaGone((ASEGA *)psly->field_0x1030))
                SetJtState(psly, 0, -1);
            else if (psly->field_0x1034 && FSmaRetracted((SMA *)psly->field_0x1034))
                SetJtState(psly, 0, -1);
            break;
        case 17:
            if (!psly->field_0x1D30 || g_2dded0.t - psly->tJts > D_FLT_002BF360)
                SetJtState(psly, 0, -1);
            break;
        case 21:
            if (FButtonPressedWithin(psly->pjoy, 0x40, 0.25f))
                SetJmpState((JMP *)psly->PvJmp(), 0x12, 0, 0);
            break;
        case 22:
            if (FButtonPressedWithin(psly->pjoy, 0x40, 0.25f)) {
                VECTORQUAD posTarget;
                if (((JTCSOBJ *)psly->ploJtcs)->ploAnchor && FIsBasicDerivedFrom(((JTCSOBJ *)psly->ploJtcs)->ploAnchor, 0xA)) {
                    CRV *pcrv = (CRV *)((JTCSOBJ *)psly->ploJtcs)->ploAnchor;
                    GetPathPosFromS(pcrv, &posTarget.q, 0, SMaxCrv(pcrv) * (0.5f - psly->uRide * 0.5f));
                } else {
                    VECTORQUAD posAnchor;
                    if (((JTCSOBJ *)psly->ploJtcs)->ploAnchor)
                        posAnchor.q = ConvertAloPos(0, psly->ploJtcs, PosLoWorld(((JTCSOBJ *)psly->ploJtcs)->ploAnchor));
                    else
                        posAnchor.q = D_002BF370;
                    MATRIX3Q mat;
                    mat = LoadRotateMatrixRad(g_2a2da0, psly->uRide * D_FLT_002BF364);
                    MATRIX4 *pmat = psly->ploJtcs->PmatWorld();
                    posTarget.q = TransformPoint(TransformVector(posAnchor.q, mat.row[0], mat.row[1], mat.row[2]),
                                                 pmat->row[0], pmat->row[1], pmat->row[2], pmat->row[3]);
                }
                QW velocity = FCalculateMuzzleVelocity__FP6VECTORT0fT0P2SO(PosLoWorld(psly), VectorSub(posTarget.q, psly->posLocal), 0.5f,
                                                                           psly->pphys->dvGravity);
                VectorHolder scale = VectorHolderFromMemory(psly->uLaunch);
                psly->Slot35(VectorScaleX(velocity, scale.m_q));
                SetJmpState((JMP *)psly->PvJmp(), 0xC, 0, 0);
                psly->velocityJump =
                    VectorSub(velocity, VectorScaleX(g_2a2dc0, DotProduct(velocity, g_2a2dc0)));
            }
            break;
        }
    } while (psly->jts != jtsStart || psly->field_0x18D0 != jtssStart);
}
