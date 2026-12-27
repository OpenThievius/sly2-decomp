// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
#include "alo.h"
#include "asega.h"
#include "xf.h"

extern "C" int FAsegaGone(ASEGA *);
void UpdateAsegaIeaCur__FP5ASEGA(ASEGA *);
extern "C" int FActDrivesXf(ACTASEG *);
extern "C" void WakeXf(ALO *, XF *);
extern "C" void SnapAsega(ASEGA *, int);

/* how SeekAsega reads its time */
enum { SEEK_FROM_START, SEEK_FROM_CURRENT, SEEK_FROM_END };

extern "C" void SeekAsega(ASEGA *pasega, int seek, float dtLocal, float svtLocal)
{
    if (FAsegaGone(pasega))
        return;
    pasega->svt = svtLocal;
    pasega->svtLocal = svtLocal * pasega->svtMaster * pasega->factor;
    float tNew;
    switch (seek) {
    case SEEK_FROM_START: tNew = dtLocal; break;
    case SEEK_FROM_CURRENT: tNew = pasega->tLocal + dtLocal; break;
    case SEEK_FROM_END: tNew = pasega->paseg->tLength + dtLocal; break;
    }
    if (tNew != pasega->tLocal) {
        pasega->tLocal = tNew;
        FWrapAsegaTime(pasega, &pasega->tLocal, &pasega->svtLocal);
        UpdateAsegaIeaCur__FP5ASEGA(pasega);
        for (ACTASEG *pact = pasega->pactFirst; pact != 0; pact = pact->pactNext) {
            if (!FActDrivesXf(pact))
                continue;
            float tClock = *pact->act.pxf->ptMin;
            if (tClock < pact->act.pxf->tMin || pact->act.pxf->tMax < tClock) {
                CallActSlot4(&pact->act);
            }
            WakeXf(pact->act.palo, pact->act.pxf);
        }
        SnapAsega(pasega, 0);
    }
    pasega->tTarget = pasega->tLocal;
}
