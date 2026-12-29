// SPDX-License-Identifier: GPL-3.0-or-later
// UpdateMurrayActive: per-frame update of Murray's state; it runs again while the state changes.
#include "murray.h"
#include "clock.h"
#include "joy.h"

extern "C" {
extern float g_dtMurrayButtonWindow;
extern float g_dtMurrayLandWindow;
struct CARRYTHROW;
void CarryThrow_Update(CARRYTHROW *pcarry);
void ClearVjoyPresses(JOY *, int);
struct ASEGA;
s32 FAsegaGone(ASEGA *asega);
struct ATTACH;
int FAttachGroundTarget(ATTACH *pattach, int arg1, int arg2);
s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
struct JT;
int FJtInFocusRange(JT *jt, int fWide);
struct JT;
int FJtLandsWithin(JT *pjt, float dt);
s32 FMurrayAttackCanChain(struct MURRAYATTACKVIEW *pmurray);
struct SMA;
s32 FSmaRetracted(SMA *psma);
struct JT;
unsigned GrfbtnJtGadget(JT *pjt, int gadget);
s32 GrfbtnVjoyPressedWithin(JOY *pjoy, u32 grfbtn, f32 dtWithin);
struct JMP;
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
void SetMurrayState(MURRAY *, int);
struct BINOC;
void StartBinoc(BINOC *binoc, int mode, void *so, void *blot);
void UpdateAttachInput(ATTACH *pattach);
void UpdateJmpBodyState(JMP *pjmp);
struct JTPIPE;
void UpdateJtActivePipe(JTPIPE *ppipe);
void UpdateMurrayAttack(MURRAY *);
void UpdateMurrayCarry(MURRAY *);
void UpdateMurrayLift(MURRAY *);
void UpdateMurrayMash(MURRAY *);
struct JTZAP;
void UpdateZap(JTZAP *zap);
void UpdateMurrayFocus(MURRAY *);
void UpdateMurrayFlop(MURRAY *);
void UpdateMurrayCharge(MURRAY *);

void UpdateMurrayActive(MURRAY *pmurray)
{
    int stateStart;
    do {
        stateStart = pmurray->state;
        switch (stateStart) {
        case MURRAYS_Jump: case MURRAYS_Flop: case MURRAYS_Lift: case MURRAYS_Mash: case MURRAYS_ThrowAim: case MURRAYS_Throw:
        case MURRAYS_Zap: case MURRAYS_CarryThrow: case 16: case 17: case 18: case MURRAYS_Pipe:
            break;
        default:
            if (g_2dded0.t - pmurray->tJump > 0.1f) {
                switch (pmurray->state) {
                case 5:
                    SetJmpState((JMP *)pmurray->PvJmp(), 16, 0, 0);
                    break;
                case 12:
                    if (pmurray->field_0x1840 == 3)
                        SetJmpState((JMP *)pmurray->PvJmp(), 11, 0, 0);
                    break;
                case 13:
                    if (pmurray->attachKind != 1 && pmurray->attachKind != 12)
                        SetJmpState((JMP *)pmurray->PvJmp(), 0, 0, 0);
                    break;
                default:
                    SetJmpState((JMP *)pmurray->PvJmp(), 0, 0, 0);
                    break;
                }
            }
            break;
        }

        switch (pmurray->state) {
        case MURRAYS_Stand: case MURRAYS_Run: case 10:
            if (!(pmurray->pjoy->grfbtn & JOYBTN_R1) && FJtInFocusRange(pmurray, 0)) {
                SetMurrayState(pmurray, 9);
            } else if (FButtonPressedWithin(pmurray->pjoy, 0x40, 0.1f)) {
                SetJmpState((JMP *)pmurray->PvJmp(), 1, 0, 0);
            } else if (GrfbtnVjoyPressedWithin(pmurray->pjoy, 0x400, 0.15f) &&
                       pmurray->FCanUseGadget(3)) {
                ClearVjoyPresses(pmurray->pjoy, 0x400);
                StartBinoc((BINOC *)pmurray->PvBinoc(), 0, 0, 0);
            } else if (FMurrayAttackCanChain((struct MURRAYATTACKVIEW *)pmurray) &&
                       FButtonPressedWithin(pmurray->pjoy, 0x10, g_dtMurrayButtonWindow)) {
                StartMurrayAttackB(pmurray);
            } else if (!FMurrayTryGrabGuard(pmurray)) {
                if (FButtonPressedWithin(pmurray->pjoy, 0x20, 0.2f)) {
                    if (!FAttachGroundTarget((ATTACH *)pmurray->PvAttach(), 0xF8FA, 0) && pmurray->field_0x13EC) {
                        pmurray->field_0x144C = 0;
                        SetMurrayState(pmurray, MURRAYS_Lift);
                    }
                } else if (FMurrayAttackCanChain((struct MURRAYATTACKVIEW *)pmurray) &&
                           FButtonPressedWithin(pmurray->pjoy, 0x80, g_dtMurrayButtonWindow)) {
                    StartMurrayAttackA(pmurray);
                } else {
                    float uStick = pmurray->pjoy->uStick;
                    if (pmurray->state == MURRAYS_Stand ? uStick > 0.1f : uStick > 0.0f) {
                        if (pmurray->pjoy->grfbtn & JOYBTN_R1)
                            SetMurrayState(pmurray, MURRAYS_Run);
                        else
                            SetMurrayState(pmurray, 10);
                    } else {
                        SetMurrayState(pmurray, MURRAYS_Stand);
                    }
                }
            }
            break;
        case MURRAYS_Jump: {
            UpdateJmpBodyState((JMP *)pmurray->PvJmp());
            switch (pmurray->field_0x2C4) {
            case 0: case 11: case 15: case 16:
                break;
            default:
                if (GrfbtnVjoyPressedWithin(pmurray->pjoy, 0x90, g_dtMurrayButtonWindow) &&
                    pmurray->FCanUseGadget(2)) {
                    int jumpState = pmurray->jmpState;
                    if (jumpState < 6) {
                        if (jumpState > 0 && !FJtLandsWithin(pmurray, g_dtMurrayLandWindow)) {
                            ClearVjoyPresses(pmurray->pjoy, 0x90);
                            pmurray->field_0x13E8 = 0;
                            SetMurrayState(pmurray, MURRAYS_Flop);
                        }
                    }
                }
                break;
            }
            break;
        }
        case MURRAYS_Attach:
            UpdateAttachInput((ATTACH *)pmurray->PvAttach());
            break;
        case MURRAYS_Zap:
            UpdateZap((JTZAP *)pmurray->PvZap());
            break;
        case MURRAYS_Flop:
            UpdateMurrayFlop(pmurray);
            break;
        case MURRAYS_Carry:
            UpdateMurrayCarry(pmurray);
            break;
        case MURRAYS_Mash:
            UpdateMurrayMash(pmurray);
            break;
        case MURRAYS_Lift:
            UpdateMurrayLift(pmurray);
            break;
        case MURRAYS_ThrowAim: case MURRAYS_Throw:
            if (FAsegaGone((ASEGA *)pmurray->field_0x1030))
                SetMurrayState(pmurray, MURRAYS_Stand);
            break;
        case MURRAYS_Attack:
            UpdateMurrayAttack(pmurray);
            break;
        case 9:
            UpdateMurrayFocus(pmurray);
            break;
        case 12:
            UpdateMurrayCharge(pmurray);
            break;
        case MURRAYS_CarryThrow:
            CarryThrow_Update((CARRYTHROW *)pmurray->PvCarry());
            break;
        case MURRAYS_Pipe:
            UpdateJtActivePipe((JTPIPE *)pmurray->PvPipe());
            break;
        case 17:
            if (pmurray->field_0x1030 && FAsegaGone((ASEGA *)pmurray->field_0x1030))
                SetMurrayState(pmurray, MURRAYS_Stand);
            else if (pmurray->field_0x1034 && FSmaRetracted((SMA *)pmurray->field_0x1034))
                SetMurrayState(pmurray, MURRAYS_Stand);
            break;
        case 21:
            if (FButtonPressedWithin(pmurray->pjoy, 0x40, 0.0f))
                SetJmpState((JMP *)pmurray->PvJmp(), 13, 0, 0);
            else if (!(pmurray->pjoy->grfbtn & GrfbtnJtGadget(pmurray, 0x10)))
                SetMurrayState(pmurray, MURRAYS_Stand);
            break;
        }
    } while (pmurray->state != stateStart);
}
}
