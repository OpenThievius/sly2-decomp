// SPDX-License-Identifier: GPL-3.0-or-later
// UpdateMurrayCarry: per-frame update of Murray's carrying states.
#include "sly2.h"
#include "murray.h"
#include "joy.h"
#include "carry.h"
#include "asega.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorquad.h"

extern "C" {
void ClearVjoyPresses(JOY *, int);
void DetachMurrayObject(MURRAY *);
s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
int FGadgetAcquired(int);
s32 GrfbtnVjoyPressedWithin(JOY *pjoy, u32 grfbtn, f32 dtWithin);
struct JMP;
void SetJmpState(JMP *pjmp, int kind, int param, void *pvBody);
void SetMurrayState(MURRAY *, int);
struct RUNBL;
void SetRunBlendU(RUNBL *prunbl, float u);
struct STEP;
void SetStepRadTarget(STEP *pstep, float rad);
struct BINOC;
void StartBinoc(BINOC *binoc, int mode, void *so, void *blot);
struct RUNBLEND;
void UpdateRunBlendFootsteps(RUNBLEND *prunblend);
QW VelLoFromAsega(float t, void *plo, ASEGA *asega);

void UpdateMurrayCarry(MURRAY *pmurray)
{
    for (;;) {
        int iapasegStart = pmurray->iapasegByIndex;
        if (iapasegStart < 3) {
            if (iapasegStart >= 0) {
                if (((int)(((CARRY *)pmurray->ploCarried)->pso->grfo >> 60) & 1) == 0) {
                    DetachMurrayObject(pmurray);
                    pmurray->ploCarried = 0;
                    SetMurrayState(pmurray, MURRAYS_Stand);
                } else if (GrfbtnVjoyPressedWithin(pmurray->pjoy, 0x40, 0.1f) && FGadgetAcquired(0x12)) {
                    ClearVjoyPresses(pmurray->pjoy, 0x40);
                    SetJmpState((JMP *)pmurray->PvJmp(), 0xF, 0, 0);
                } else if (FButtonPressedWithin(pmurray->pjoy, 0xA0, 0.0f)) {
                    SetMurrayState(pmurray, MURRAYS_ThrowAim);
                } else if (FButtonPressedWithin(pmurray->pjoy, 0x10, 0.0f) && pmurray->pasegThrow) {
                    pmurray->field_0x143C = 0;
                    SetMurrayState(pmurray, MURRAYS_Throw);
                } else if (GrfbtnVjoyPressedWithin(pmurray->pjoy, 0x400, 0.15f) && pmurray->FCanUseGadget(3)) {
                    ClearVjoyPresses(pmurray->pjoy, 0x400);
                    StartBinoc((BINOC *)pmurray->PvBinoc(), 0, 0, 0);
                } else {
                    float uStick = pmurray->pjoy->uStick;
                    if (pmurray->iapasegByIndex == 0 ? uStick > 0.1f : uStick > 0.0f) {
                        if ((pmurray->pjoy->grfbtn & JOYBTN_R1) && FGadgetAcquired(0x12))
                            SetMurrayCarryState(pmurray, 2);
                        else
                            SetMurrayCarryState(pmurray, 1);
                    } else {
                        SetMurrayCarryState(pmurray, 0);
                    }
                }
            }
        }
        if (pmurray->iapasegByIndex == iapasegStart || pmurray->state != MURRAYS_Carry)
            break;
    }

    switch (pmurray->iapasegByIndex) {
    case 0:
        break;
    case 1:
        SetStepRadTarget(pmurray, pmurray->pjoy->radStick);
        SetRunBlendU((RUNBL *)pmurray->runBlendCarry, pmurray->pjoy->uStick);
        UpdateRunBlendFootsteps((RUNBLEND *)pmurray->runBlendCarry);
        break;
    case 2:
        SetStepRadTarget(pmurray, pmurray->pjoy->radStick);
        {
            ASEGA *pasega = (ASEGA *)pmurray->field_0x1030;
            QW velocity = VelLoFromAsega(pasega->tLocal, pmurray, pasega);
            VECTORQUAD scale;
            scale.q = VectorFromFloat(-1.0f);
            pmurray->velGoal = VectorScaleX(velocity, scale.q);
        }
        break;
    }
}
}
