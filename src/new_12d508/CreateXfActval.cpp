#include "sly2.h"
#include "act.h"
extern "C" ACT *PactNewForXf(int, ALO *, XF *, int, int);
extern "C" void InsertXfAct(ALO *, XF *, ACT *);

extern "C" ACTVAL *CreateXfActval(float tGoal, ALO *palo, XF *pxf, int priority, QW posGoal, QW velGoal)
{
    ACTVAL *pact = (ACTVAL *)PactNewForXf(8, palo, pxf, priority, 0x11);
    pact->tGoal = tGoal;
    pact->posGoal = posGoal;
    pact->velGoal = velGoal;
    InsertXfAct(palo, pxf, &pact->act);
    return pact;
}
