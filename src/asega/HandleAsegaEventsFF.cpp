#include "asega.h"
extern "C" s32 FAsegaGone(ASEGA *asega);

/* HandleAsegaEvents for a fast forward: only the kinds of event listed in the switch are handled */
extern "C" void HandleAsegaEventsFF(ASEGA *pasega)
{
    if (pasega->paseg->cea == 0)
        return;
    ASEGAHOLD hold(pasega);
    pasega->tTarget = pasega->tLocal;
    while (!FAsegaGone(pasega)) {
        float tTarget = pasega->tTarget;
        ASEGEVENT *pea;
        if (pasega->iea < pasega->paseg->cea) {
            pea = (ASEGEVENT *)(pasega->iea * sizeof(ASEGEVENT) + (uptr)pasega->paseg->aea);
            if (pea->tLocal <= tTarget && pasega->svtLocal >= 0.0f) {
                pasega->iea += 1;
                goto dispatch;
            }
        }
        {
            ASEG *paseg = pasega->paseg;
            int iea = pasega->iea;
            if (iea > 0) {
                if (tTarget <= paseg->aea[iea - 1].tLocal && pasega->svtLocal < 0.0f) {
                    pasega->iea = iea - 1;
                    pea = (ASEGEVENT *)((uptr)paseg->aea + (iea - 1) * sizeof(ASEGEVENT));
                    goto dispatch;
                }
            }
        }
        pasega->tLocal = tTarget;
        break;
    dispatch:
        switch (pea->eatyp) {
        case 7: case 8: case 11: case 13: case 14: case 15: case 16:
        case 21: case 22: case 23: case 24:
            HandleAsegaEvent(pasega, pea);
            break;
        }
    }
}
