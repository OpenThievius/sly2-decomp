#include "act.h"
struct ALO;
extern "C" void InvalidateXfSegment(LO *plo, XF *pxf);

extern "C" void RemoveXfAct(ALO *palo, XF *pxf, ACT *pact)
{
    ACT *pactTopOld = pxf->pactFirst;
    ACT **ppactLink = &pxf->pactFirst;
    for (ACT *pactCur = pactTopOld; pactCur != 0; pactCur = pactCur->pactNext) {
        if (pactCur == pact) {
            *ppactLink = pactCur->pactNext;
            if (pxf->pactFirst != pactTopOld) {
                InvalidateXfSegment((LO *)palo, pxf);
                CallActSlot2(pactTopOld);
                if (pxf->pactFirst != 0)
                    CallActSlot1(pxf->pactFirst);
            } else if (pactTopOld != 0) {
                CallActSlot3(pactTopOld);
            }
            return;
        }
        ppactLink = &pactCur->pactNext;
    }
}
