#include "goalpatrol.h"
extern "C" {
void AddGuardSgs(STEP *, int);
void func_001EEF68(GOAL *);
void func_001FEE90(void *);
extern char B_003DD040;
}
extern "C" void func_0014A1B0(GOALPATROL *pgoal) {
    func_001EEF68(pgoal);
    func_001FEE90(&B_003DD040);
    AddGuardSgs(pgoal->pstep, 0x24);
    pgoal->state = GOALPATROLSTATE_Nil;
    pgoal->inodeTarget = -1;
    pgoal->inodeCur = -1;
}
