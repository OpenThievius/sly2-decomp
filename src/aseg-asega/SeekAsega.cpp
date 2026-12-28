// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
#include "alo.h"
#include "asega.h"
#include "xf.h"

extern "C" s32 FAsegaGone(ASEGA *asega);
void UpdateAsegaIeaCur__FP5ASEGA(ASEGA *);
extern "C" int FActDrivesXf(ACT *pact);
extern "C" void WakeXf(SO *pso, XF *pxf);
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
            if (!FActDrivesXf((ACT *)pact))
                continue;
            float gMin = *pact->act.pxf->ptMin;
            if (gMin < pact->act.pxf->tMin || pact->act.pxf->tMax < gMin) {
                CallActSlot4(&pact->act);
            }
            WakeXf(pact->act.palo, pact->act.pxf);
        }
        SnapAsega(pasega, 0);
    }
    pasega->tTarget = pasega->tLocal;
}
