// SPDX-License-Identifier: GPL-3.0-or-later
#include "murray.h"
#include "stepguard.h"
#include "goals.h"
#include "lm.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" s32 FIsGuardInSgs(struct STEPGUARD *pguard, s32 sgs);
struct JOY;
extern "C" s32 GrfbtnVjoyPressedWithin(JOY *pjoy, u32 grfbtn, f32 dtWithin);
struct JOY;
extern "C" s32 FButtonPressedWithin(struct JOY *pjoy, u32 grfbtn, f32 dt);
extern "C" GOAL *GoalStack_PgoalFind(GOALSTACK *stack, int cid);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" int FCheckLm__FP2LMf(LM *, float);
extern "C" void GoalAnimLeap_SetState(GOALGRAB *, int);
extern "C" void StartMurrayLiftGuard(MURRAY *, LO *);
extern "C" void SetMurrayState(MURRAY *, int);
extern LM D_002C09B0;
extern LM D_002C09C0;
extern float D_FLT_002C09AC;
extern float D_FLT_002C09B8;

extern "C" int FMurrayTryGrabGuard(MURRAY *pmurray)
{
    STEPGUARD *pguard = pmurray->field_0x10DC;
    if (pguard == 0)
        return 0;
    if (!FIsGuardInSgs(pguard, 0x17) || !GrfbtnVjoyPressedWithin(pmurray->pjoy, 0xA0, 0.15f))
        return 0;
    GOALGRAB *pgoal = (GOALGRAB *)GoalStack_PgoalFind(&pmurray->field_0x10DC->goalstack, GOALCID_Grab);
    if (pgoal->phase >= 3)
        return 0;
    if (pgoal->psoHeld != (SO *)pmurray)
        return 0;
    int fLift = 0;
    QW delta;
    QW posGuard = PosLoWorld(pmurray->field_0x10DC);
    delta = PosLoWorld(pmurray);
    delta = VectorSub(posGuard, delta);
    if (LaneX(SqrtX(SquaredLengthXy(delta))) < D_FLT_002C09AC && FCheckLm__FP2LMf(&D_002C09B0, LaneZInGeneralRegister(delta))
        && pmurray->field_0x10DC->field_0xFEC != 0) {
        fLift = FButtonPressedWithin(pmurray->pjoy, 0x20, 0.15f) != 0;
    }
    if (fLift) {
        GoalAnimLeap_SetState(pgoal, 2);
        StartMurrayLiftGuard(pmurray, pmurray->field_0x10DC->field_0xFEC);
        return 1;
    }
    int fAttack = 0;
    if (LaneX(SqrtX(SquaredLengthXy(delta))) < D_FLT_002C09B8 && FCheckLm__FP2LMf(&D_002C09C0, LaneZInGeneralRegister(delta))
        && pmurray->field_0x180C != 0) {
        fAttack = FButtonPressedWithin(pmurray->pjoy, 0x80, 0.15f) != 0;
    }
    if (fAttack) {
        SetMurrayState(pmurray, MURRAYS_Attack);
        SetMurrayAttackState(pmurray, 4);
        return 1;
    }
    return 0;
}
