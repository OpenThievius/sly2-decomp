#include "goalpatrol.h"
struct SNDSYSTEM;
extern "C" {
extern "C" void AddGuardSgs(STEPGUARD *pguard, int sgs);
void Goal_Init(GOAL *pgoal);
void func_001FEE90(SNDSYSTEM *self);
extern SNDSYSTEM g_sndsystem;
}
extern "C" void GoalPatrol_Init(GOALPATROL *pgoal) {
    Goal_Init(pgoal);
    func_001FEE90(&g_sndsystem);
    AddGuardSgs((STEPGUARD *)pgoal->pstep, 0x24);
    pgoal->state = GOALPATROLSTATE_Nil;
    pgoal->inodeTarget = -1;
    pgoal->inodeCur = -1;
}
