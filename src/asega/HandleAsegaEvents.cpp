#include "asega.h"
extern "C" s32 FAsegaGone(ASEGA *asega);

/* handles, one at a time, the events the clock has passed, forwards or backwards */
extern "C" void HandleAsegaEvents(ASEGA *pasega)
{
    if (pasega->paseg->cea == 0)
        return;
    ASEGAHOLD hold(pasega);
    pasega->tTarget = pasega->tLocal;
    while (!FAsegaGone(pasega)) {
        if (pasega->iea < pasega->paseg->cea) {
            ASEGEVENT *pea = (ASEGEVENT *)(pasega->iea * sizeof(ASEGEVENT) + (uptr)pasega->paseg->aea);
            float tEvent = pea->tLocal;
            if (tEvent < pasega->tTarget || (pasega->tTarget == tEvent && pasega->svtLocal > 0.0f)) {
                pasega->iea += 1;
                HandleAsegaEvent(pasega, pea);
                continue;
            }
        }
        ASEG *paseg = pasega->paseg;
        int iea = pasega->iea;
        if (iea > 0) {
            float tPrev = paseg->aea[iea - 1].tLocal;
            if (pasega->tTarget < tPrev || (pasega->tTarget == tPrev && pasega->svtLocal < 0.0f)) {
                pasega->iea = iea - 1;
                HandleAsegaEvent(pasega, (ASEGEVENT *)((uptr)paseg->aea + (iea - 1) * sizeof(ASEGEVENT)));
                continue;
            }
        }
        pasega->tLocal = pasega->tTarget;
        break;
    }
}
