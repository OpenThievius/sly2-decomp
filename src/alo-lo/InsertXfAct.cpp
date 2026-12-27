#include "sly2.h"
#include "act.h"
struct ALO;
extern "C" void InvalidateXfSegment(ALO *, XF *);
extern "C" void InsertXfAct(ALO *palo, XF *pxf, ACT *pact)
{
    ACT **ppactLink = &pxf->pactFirst;
    ACT *pactTopOld = pxf->pactFirst;
    for (ACT *pactCur = pactTopOld; pactCur && pactCur->priority > pact->priority; pactCur = pactCur->pactNext)
        ppactLink = &pactCur->pactNext;
    pact->pactNext = *ppactLink;
    *ppactLink = pact;
    if (pxf->pactFirst != pactTopOld) {
        InvalidateXfSegment(palo, pxf);
        if (pactTopOld)
            CallActSlot2(pactTopOld);
        CallActSlot1(pxf->pactFirst);
    } else {
        if (pactTopOld)
            CallActSlot3(pactTopOld);
    }
}
