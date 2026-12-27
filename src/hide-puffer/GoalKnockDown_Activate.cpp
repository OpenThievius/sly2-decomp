// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "stepguard.h"
#include "sw.h"
struct CAMERAFOLLOW;
struct DIFFICULTY;
extern SW B_003DD490;
extern CAMERAFOLLOW B_002DEB30;
extern DIFFICULTY B_002DE578;
extern "C" {
int func_001F78A0(unsigned mask);
void GoalHit_Activate(GOALHIT *pgoal);
PO *PpoSwFocusBase(SW *psw);
void bevy_camera_follow_activity(void *mgr, int event, void *arg);
QW ConvertAloPos(LO *ploFrom, LO *ploTo, QW pos);
void OnDifficultyBreak(DIFFICULTY *pdifficulty, QW pos, int cprize, int dPrize, void *plo);
struct SO;
void RecalcSwOxfFilterForObject(SW *world, SO *object);
void ResetSensorStates(SENSOR *psensor);
}

/* where a guard's prizes appear, in the guard's own space */
static inline void GetGuardPrizePos(STEPGUARD *pguard, QW *ppos)
{
    *ppos = pguard->posPrize;
}

extern "C" void GoalKnockDown_Activate(GOALHIT *pgoal)
{
    pgoal->panimref = &GOAL_GUARD(pgoal)->aarefC[func_001F78A0(pgoal->args.grfHit)];
    if (pgoal->panimref->kind == -1)
        pgoal->panimref = 0;
    GoalHit_Activate(pgoal);
    if (GOAL_GUARD(pgoal)->field_0x330 == 0) {
        GOAL_GUARD(pgoal)->field_0x330 = 1;
        if (pgoal->args.arg == PpoSwFocusBase(&B_003DD490))
            bevy_camera_follow_activity(&B_002DEB30, 0x18, pgoal->pstep);
        else
            bevy_camera_follow_activity(&B_002DEB30, 0x17, pgoal->pstep);
        int cprize;
        if (GOAL_GUARD(pgoal)->cprize >= 0) {
            cprize = GOAL_GUARD(pgoal)->cprize;
        } else {
            cprize = 0;
            for (int iguardact = GOAL_GUARD(pgoal)->iguardactCur; iguardact < GOAL_GUARD(pgoal)->cguardact; iguardact++) {
                GUARDACT *pguardact = &GOAL_GUARD(pgoal)->aguardact[iguardact];
                if (pguardact->oid == 0x2B3)
                    cprize += pguardact->cprize;
            }
            cprize = (cprize + 1) / 2;
        }
        QW posPrize;
        GetGuardPrizePos(GOAL_GUARD(pgoal), &posPrize);
        QW posWorld = ConvertAloPos(pgoal->pstep, 0, posPrize);
        OnDifficultyBreak(&B_002DE578, posWorld, cprize, GOAL_GUARD(pgoal)->dPrize, pgoal->pstep);
        RecalcSwOxfFilterForObject(&B_003DD490, pgoal->pstep);
        ResetSensorStates(GOAL_GUARD(pgoal)->psensor);
    }
}
