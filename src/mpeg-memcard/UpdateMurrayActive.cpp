// SPDX-License-Identifier: GPL-3.0-or-later
// UpdateMurrayActive: per-frame update of Murray's state; it runs again while the state changes.
#include "murray.h"
#include "clock.h"
#include "joy.h"

extern "C" {
extern float D_002C08DC;
extern float D_002C08E0;
void CarryThrow_Update(void *);
void ClearVjoyPresses(JOY *, int);
int FAsegaGone(void *);
int FAttachGroundTarget(void *, int, int);
s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
struct JT;
int FJtInFocusRange(JT *jt, int fWide);
struct JT;
int FJtLandsWithin(JT *pjt, float dt);
int FMurrayAttackCanChain(MURRAY *);
int FSmaRetracted(void *);
struct JT;
unsigned GrfbtnJtGadget(JT *pjt, int gadget);
s32 GrfbtnVjoyPressedWithin(JOY *pjoy, u32 grfbtn, f32 dtWithin);
void SetJmpState(void *, int, int, int);
void SetMurrayState(MURRAY *, int);
void StartBinoc(void *, int, int, int);
void UpdateAttachInput(void *);
void UpdateJmpBodyState(void *);
void UpdateJtActivePipe(void *);
void UpdateMurrayAttack(MURRAY *);
void UpdateMurrayCarry(MURRAY *);
void UpdateMurrayLift(MURRAY *);
void UpdateMurrayMash(MURRAY *);
void UpdateZap(void *);
void func_001B5990(MURRAY *);
void func_001B6BA8(MURRAY *);
void func_001B8EC0(MURRAY *);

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
                    SetJmpState(pmurray->PvJmp(), 16, 0, 0);
                    break;
                case 12:
                    if (pmurray->field_0x1840 == 3)
                        SetJmpState(pmurray->PvJmp(), 11, 0, 0);
                    break;
                case 13:
                    if (pmurray->attachKind != 1 && pmurray->attachKind != 12)
                        SetJmpState(pmurray->PvJmp(), 0, 0, 0);
                    break;
                default:
                    SetJmpState(pmurray->PvJmp(), 0, 0, 0);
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
                SetJmpState(pmurray->PvJmp(), 1, 0, 0);
            } else if (GrfbtnVjoyPressedWithin(pmurray->pjoy, 0x400, 0.15f) &&
                       pmurray->FCanUseGadget(3)) {
                ClearVjoyPresses(pmurray->pjoy, 0x400);
                StartBinoc(pmurray->PvBinoc(), 0, 0, 0);
            } else if (FMurrayAttackCanChain(pmurray) &&
                       FButtonPressedWithin(pmurray->pjoy, 0x10, D_002C08DC)) {
                StartMurrayAttackB(pmurray);
            } else if (!FMurrayTryGrabGuard(pmurray)) {
                if (FButtonPressedWithin(pmurray->pjoy, 0x20, 0.2f)) {
                    if (!FAttachGroundTarget(pmurray->PvAttach(), 0xF8FA, 0) && pmurray->field_0x13EC) {
                        pmurray->field_0x144C = 0;
                        SetMurrayState(pmurray, MURRAYS_Lift);
                    }
                } else if (FMurrayAttackCanChain(pmurray) &&
                           FButtonPressedWithin(pmurray->pjoy, 0x80, D_002C08DC)) {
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
            UpdateJmpBodyState(pmurray->PvJmp());
            switch (pmurray->field_0x2C4) {
            case 0: case 11: case 15: case 16:
                break;
            default:
                if (GrfbtnVjoyPressedWithin(pmurray->pjoy, 0x90, D_002C08DC) &&
                    pmurray->FCanUseGadget(2)) {
                    int jumpState = pmurray->jmpState;
                    if (jumpState < 6) {
                        if (jumpState > 0 && !FJtLandsWithin(pmurray, D_002C08E0)) {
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
            UpdateAttachInput(pmurray->PvAttach());
            break;
        case MURRAYS_Zap:
            UpdateZap(pmurray->PvZap());
            break;
        case MURRAYS_Flop:
            func_001B6BA8(pmurray);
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
            if (FAsegaGone(pmurray->field_0x1030))
                SetMurrayState(pmurray, MURRAYS_Stand);
            break;
        case MURRAYS_Attack:
            UpdateMurrayAttack(pmurray);
            break;
        case 9:
            func_001B5990(pmurray);
            break;
        case 12:
            func_001B8EC0(pmurray);
            break;
        case MURRAYS_CarryThrow:
            CarryThrow_Update(pmurray->PvCarry());
            break;
        case MURRAYS_Pipe:
            UpdateJtActivePipe(pmurray->PvPipe());
            break;
        case 17:
            if (pmurray->field_0x1030 && FAsegaGone(pmurray->field_0x1030))
                SetMurrayState(pmurray, MURRAYS_Stand);
            else if (pmurray->field_0x1034 && FSmaRetracted(pmurray->field_0x1034))
                SetMurrayState(pmurray, MURRAYS_Stand);
            break;
        case 21:
            if (FButtonPressedWithin(pmurray->pjoy, 0x40, 0.0f))
                SetJmpState(pmurray->PvJmp(), 13, 0, 0);
            else if (!(pmurray->pjoy->grfbtn & GrfbtnJtGadget(pmurray, 0x10)))
                SetMurrayState(pmurray, MURRAYS_Stand);
            break;
        }
    } while (pmurray->state != stateStart);
}
}
