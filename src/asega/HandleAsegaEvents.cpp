#include "asega.h"
extern "C" int FAsegaGone(ASEGA *);
extern "C" void HandleAsegaEvent(ASEGA *, ASEGEVENT *);

extern "C" void HandleAsegaEvents(ASEGA *pasega)
{
    if (pasega->paseg->cea == 0)
        return;
    ASEGAHOLD hold(pasega);
    float zero = 0.0f;
    pasega->tTarget = pasega->tLocal;
    while (!FAsegaGone(pasega)) {
        if (pasega->iea < pasega->paseg->cea) {
            ASEGEVENT *pea = (ASEGEVENT *)(pasega->iea * sizeof(ASEGEVENT) + (uptr)pasega->paseg->aea);
            float tEvent = pea->tLocal;
            if (tEvent < pasega->tTarget || (pasega->tTarget == tEvent && zero < pasega->svtLocal)) {
                pasega->iea += 1;
                HandleAsegaEvent(pasega, pea);
                continue;
            }
        }
        ASEG *paseg = pasega->paseg;
        int iea = pasega->iea;
        if (iea > 0) {
            float tPrev = ((ASEGEVENT *)(iea * sizeof(ASEGEVENT) + (uptr)paseg->aea))[-1].tLocal;
            if (pasega->tTarget < tPrev || (pasega->tTarget == tPrev && pasega->svtLocal < zero)) {
                pasega->iea = iea - 1;
                HandleAsegaEvent(pasega, (ASEGEVENT *)((uptr)paseg->aea + (iea - 1) * sizeof(ASEGEVENT)));
                continue;
            }
        }
        pasega->tLocal = pasega->tTarget;
        break;
    }
}
