#include "sly2.h"
#include "act.h"
extern "C" ACT *PactNewForXf(int, ALO *, XF *, int, int);
extern "C" void InsertXfAct(ALO *, XF *, ACT *);

extern "C" ACT4 *CreateXfActbank(ALO *palo, XF *pxf, int priority, int xfk, float uBank, float dtPredict)
{
    ACT4 *pact = (ACT4 *)PactNewForXf(4, palo, pxf, priority, xfk);
    pact->uBank = uBank;
    pact->dtPredict = dtPredict;
    InsertXfAct(palo, pxf, &pact->act);
    return pact;
}
