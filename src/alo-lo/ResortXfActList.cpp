/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "act.h"
struct ALO;
void InvalidateXfSegment(ALO *, XF *);
void ResortXfActList(ALO *palo, XF *pxf)
{
    ACT *apact[16];
    int cpact = 0;
    ACT *pactCur = pxf->pactFirst;
    while (pactCur) {
        apact[cpact++] = pactCur;
        pactCur = pactCur->pactNext;
    }
    ACT *pactTopOld = pxf->pactFirst;
    pxf->pactFirst = 0;
    for (cpact--; cpact >= 0; cpact--) {
        ACT *pact = apact[cpact];
        ACT **ppactLink = &pxf->pactFirst;
        ACT *pactAt = pxf->pactFirst;
        while (pactAt) {
            if (!(pactAt->priority > pact->priority))
                break;
            ppactLink = &pactAt->pactNext;
            pactAt = pactAt->pactNext;
        }
        pact->pactNext = *ppactLink;
        *ppactLink = pact;
    }
    if (pxf->pactFirst != pactTopOld) {
        InvalidateXfSegment(palo, pxf);
        if (pactTopOld)
            CallActSlot2(pactTopOld);
        if (pxf->pactFirst)
            CallActSlot1(pxf->pactFirst);
    } else if (pactTopOld) {
        CallActSlot3(pactTopOld);
    }
}
