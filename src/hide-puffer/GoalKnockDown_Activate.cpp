// SPDX-License-Identifier: GPL-3.0-or-later
#include "goals.h"
#include "stepguard.h"
#include "sw.h"
#include "types.h"
struct CAMERAFOLLOW;
struct DIFFICULTY;
extern SW g_sw;
extern CAMERAFOLLOW g_jobmgr;
extern DIFFICULTY g_difficulty;
extern "C" {
int ItakFromGrftak(unsigned mask);
void GoalHit_Activate(GOALHIT *pgoal);
PO *PpoSwFocusBase(SW *psw);
void bevy_camera_follow_activity(void *mgr, int event, void *arg);
QW ConvertAloPos(LO *ploFrom, LO *ploTo, QW pos);
void OnDifficultyBreak(DIFFICULTY *pdiff, QW pos, int cprize, int dPrize, SO *pso);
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
    pgoal->panimref = &GOAL_GUARD(pgoal)->aarefC[ItakFromGrftak(pgoal->args.grfHit)];
    if (pgoal->panimref->kind == -1)
        pgoal->panimref = 0;
    GoalHit_Activate(pgoal);
    if (GOAL_GUARD(pgoal)->field_0x330 == 0) {
        GOAL_GUARD(pgoal)->field_0x330 = 1;
        if (pgoal->args.arg == PpoSwFocusBase(&g_sw))
            bevy_camera_follow_activity(&g_jobmgr, 0x18, pgoal->pstep);
        else
            bevy_camera_follow_activity(&g_jobmgr, 0x17, pgoal->pstep);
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
        OnDifficultyBreak(&g_difficulty, posWorld, cprize, GOAL_GUARD(pgoal)->dPrize, pgoal->pstep);
        RecalcSwOxfFilterForObject(&g_sw, pgoal->pstep);
        ResetSensorStates(GOAL_GUARD(pgoal)->psensor);
    }
}
