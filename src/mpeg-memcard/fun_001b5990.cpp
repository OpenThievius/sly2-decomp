// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "joy.h"
struct PASEGA { char pad[0x40]; float scale; };

extern "C" {
extern float D_002C08DC;
void ClearVjoyPresses(JOY *, int);
int FAttachGroundTarget(void *, int, int);
int FButtonPressedWithin(JOY *, int, float);
int FJtInFocusRange(MURRAY *, int);
int FMurrayAttackCanChain(MURRAY *);
int FMurrayTryGrabGuard(MURRAY *);
int GrfbtnVjoyPressedWithin(JOY *, int, float);
void SetJmpState(void *, int, int, int);
void SetMurrayState(MURRAY *, int);
void SetRunBlendU(void *, float);
void SetStepRadTarget(MURRAY *, float);
QW SetVectorCylind__FP6VECTORfff(float, float, float);
void SolvePlainBlendWeights(MURRAY *, void *, int);
void StartBinoc(void *, int, int, int);
void StartMurrayAttackA(MURRAY *);
void StartMurrayAttackB(MURRAY *);
void UpdateRunBlendFootsteps(void *);
void func_001B5D30(MURRAY *, int);
void func_002046F0(MURRAY *, STEPGUARD *);

void func_001B5990(MURRAY *pmurray)
{
    int stateStart;
    int stateEnd;
    for (;;) {
        stateStart = pmurray->field_0x17F4;
        if (stateStart < 3) {
          if (stateStart >= 0) {
            if ((pmurray->pjoy->grfbtn & 8) != 0 || FJtInFocusRange(pmurray, 1) == 0) {
                SetMurrayState(pmurray, 0);
            } else {
                if (FButtonPressedWithin(pmurray->pjoy, 0x40, 0.1f)) {
                    SetJmpState((char *)pmurray + 0x2C0, 1, 0, 0);
                } else if (!FMurrayTryGrabGuard(pmurray)) {
                    if (FButtonPressedWithin(pmurray->pjoy, 0x20, 0.2f)) {
                        if (!FAttachGroundTarget((char *)pmurray + 0x4C0, 0x80, 0) && pmurray->field_0x13EC) {
                            pmurray->field_0x144C = 0;
                            SetMurrayState(pmurray, 4);
                        }
                    } else if (FMurrayAttackCanChain(pmurray) && FButtonPressedWithin(pmurray->pjoy, 0x80, D_002C08DC)) {
                        StartMurrayAttackA(pmurray);
                    } else if (GrfbtnVjoyPressedWithin(pmurray->pjoy, 0x400, 0.15f) && pmurray->FCanUseGadget(3)) {
                        ClearVjoyPresses(pmurray->pjoy, 0x400);
                        StartBinoc((char *)pmurray + 0xF00, 0, 0, 0);
                    } else if (FMurrayAttackCanChain(pmurray) && FButtonPressedWithin(pmurray->pjoy, 0x10, D_002C08DC)) {
                        StartMurrayAttackB(pmurray);
                    } else {
                        float uStick = pmurray->pjoy->uStick;
                        if (pmurray->state == 0 ? uStick > 0.1f : uStick > 0.0f)
                            func_001B5D30(pmurray, 2);
                        else
                            func_001B5D30(pmurray, 0);
                    }
                }
            }
          }
        }
        stateEnd = pmurray->field_0x17F4;
        if (stateEnd == stateStart || pmurray->state != 9)
            break;
    }

    switch (stateEnd) {
    case 0:
        func_002046F0(pmurray, pmurray->field_0x10DC);
        break;
    case 2: {
        func_002046F0(pmurray, pmurray->field_0x10DC);
        JOY *pjoy = pmurray->pjoy;
        float distance = LaneX(SqrtX(SquaredLengthXy(*(QW *)((char *)pmurray + 0x1720))));
        QW goal = SetVectorCylind__FP6VECTORfff(pjoy->radStick + 3.1415927f,
                                                pjoy->uStick * distance * ((PASEGA *)pmurray->field_0x1030)->scale, 0.0f);
        pmurray->velGoal = goal;
        QW *rows = (QW *)&pmurray->matHeading;
        QW row0 = rows[0];
        QW row1 = rows[1];
        QW row2 = rows[2];
        QW local = RowDots(row0, row1, row2, goal);
        pmurray->field_0x1038 = -1;
        pmurray->velGoal = local;
        SolvePlainBlendWeights(pmurray, (char *)pmurray + 0x16F0, *(int *)((char *)pmurray + 0x17F0));
        break;
    }
    case 1: {
        char *prun = (char *)pmurray + 0x1630;
        SetStepRadTarget(pmurray, pmurray->pjoy->radStick);
        SetRunBlendU(prun, pmurray->pjoy->uStick);
        UpdateRunBlendFootsteps(prun);
        break;
    }
    }
}
}
