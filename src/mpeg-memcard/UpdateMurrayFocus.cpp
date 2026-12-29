// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "joy.h"
#include "asega.h"
struct RUNBLEND;
struct BLENDENTRY;
struct RUNBL;
struct JMP;
struct ATTACH;

extern "C" {
extern float g_dtMurrayButtonWindow;
void ClearVjoyPresses(JOY *, int);
int FAttachGroundTarget(ATTACH *pattach, int arg1, int arg2);
s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
struct JT;
int FJtInFocusRange(JT *jt, int fWide);
int FMurrayAttackCanChain(MURRAY *);
s32 GrfbtnVjoyPressedWithin(JOY *pjoy, u32 grfbtn, f32 dtWithin);
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
void SetMurrayState(MURRAY *, int);
void SetRunBlendU(RUNBL *prunbl, float u);
struct STEP;
void SetStepRadTarget(STEP *pstep, float rad);
QW ComputePolarOffset(float, float, float);
void SolvePlainBlendWeights(JT *pjt, BLENDENTRY *aent, void *pasegbl);
void StartBinoc(BINOC *binoc, int mode, void *so, void *blot);
void UpdateRunBlendFootsteps(RUNBLEND *prunblend);
void TurnStepToLo(void *pstep, void *plo);

void UpdateMurrayFocus(MURRAY *pmurray)
{
    int stateStart;
    int stateEnd;
    for (;;) {
        stateStart = pmurray->field_0x17F4;
        if (stateStart < 3) {
          if (stateStart >= 0) {
            if ((pmurray->pjoy->grfbtn & JOYBTN_R1) != 0 || FJtInFocusRange(pmurray, 1) == 0) {
                SetMurrayState(pmurray, MURRAYS_Stand);
            } else if (FButtonPressedWithin(pmurray->pjoy, 0x40, 0.1f)) {
                SetJmpState((JMP *)pmurray->PvJmp(), 1, 0, 0);
            } else if (!FMurrayTryGrabGuard(pmurray)) {
                if (FButtonPressedWithin(pmurray->pjoy, 0x20, 0.2f)) {
                    if (!FAttachGroundTarget((ATTACH *)pmurray->PvAttach(), 0x80, 0) && pmurray->field_0x13EC) {
                        pmurray->field_0x144C = 0;
                        SetMurrayState(pmurray, MURRAYS_Lift);
                    }
                } else if (FMurrayAttackCanChain(pmurray) && FButtonPressedWithin(pmurray->pjoy, 0x80, g_dtMurrayButtonWindow)) {
                    StartMurrayAttackA(pmurray);
                } else if (GrfbtnVjoyPressedWithin(pmurray->pjoy, 0x400, 0.15f) && pmurray->FCanUseGadget(3)) {
                    ClearVjoyPresses(pmurray->pjoy, 0x400);
                    StartBinoc((BINOC *)pmurray->PvBinoc(), 0, 0, 0);
                } else if (FMurrayAttackCanChain(pmurray) && FButtonPressedWithin(pmurray->pjoy, 0x10, g_dtMurrayButtonWindow)) {
                    StartMurrayAttackB(pmurray);
                } else {
                    float uStick = pmurray->pjoy->uStick;
                    if (pmurray->state == MURRAYS_Stand ? uStick > 0.1f : uStick > 0.0f)
                        SetMurrayFocusState(pmurray, 2);
                    else
                        SetMurrayFocusState(pmurray, 0);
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
        TurnStepToLo(pmurray, pmurray->field_0x10DC);
        break;
    case 2: {
        TurnStepToLo(pmurray, pmurray->field_0x10DC);
        JOY *pjoy = pmurray->pjoy;
        float distance = LaneX(SqrtX(SquaredLengthXy(*(QW *)(pmurray->blendFocus + 0x30))));
        QW velocity = ComputePolarOffset(pjoy->radStick + 3.1415927f,
                                         pjoy->uStick * distance * ((ASEGA *)pmurray->field_0x1030)->svtLocal, 0.0f);
        pmurray->velGoal = velocity;
        QW *prow = pmurray->matHeading.row;
        QW row0 = prow[0];
        QW row1 = prow[1];
        QW row2 = prow[2];
        QW velocityLocal = RowDots(row0, row1, row2, velocity);
        pmurray->field_0x1038 = -1;
        pmurray->velGoal = velocityLocal;
        SolvePlainBlendWeights(pmurray, (BLENDENTRY *)pmurray->blendFocus, pmurray->pasegFocusState2);
        break;
    }
    case 1:
        SetStepRadTarget(pmurray, pmurray->pjoy->radStick);
        SetRunBlendU((RUNBL *)pmurray->runBlendD, pmurray->pjoy->uStick);
        UpdateRunBlendFootsteps((RUNBLEND *)pmurray->runBlendD);
        break;
    }
}
}
