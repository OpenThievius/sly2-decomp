#include "goalpatrol.h"
extern "C" {
void AddGuardSgs(STEP *, int);
void Goal_Init(GOAL *);
void func_001FEE90(void *);
extern char g_sndsystem;
}
extern "C" void func_0014A1B0(GOALPATROL *pgoal) {
    Goal_Init(pgoal);
    func_001FEE90(&g_sndsystem);
    AddGuardSgs(pgoal->pstep, 0x24);
    pgoal->state = GOALPATROLSTATE_Nil;
    pgoal->inodeTarget = -1;
    pgoal->inodeCur = -1;
}
