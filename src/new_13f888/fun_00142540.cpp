#include "sly2.h"
#include "goals.h"
#include "step.h"
extern "C" void GoalStack_Clear(GOALSTACK *);
extern "C" GOALPARTNERFOLLOW *func_00205438(STEP *, int);
extern "C" void func_00142540(STEP *self, int arg1, QW arg2)
{
    GoalStack_Clear(self->pgoalstack());
    if (arg1 != 0) {
        GOALPARTNERFOLLOW *go = func_00205438(self, 0xC2);
        go->ploLeader = (LO *)arg1;
        go->offset = arg2;
        go->Activate();
    }
}
