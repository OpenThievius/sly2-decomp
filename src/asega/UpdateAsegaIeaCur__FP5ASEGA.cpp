#include "asega.h"

/* sets the event index to suit the current time and direction of play */
extern "C" void UpdateAsegaIeaCur__FP5ASEGA(ASEGA *pasega)
{
    int cea = pasega->paseg->cea;
    if (cea == 0)
        return;
    int iea = cea;
    if (pasega->svtLocal >= 0.0f) {
        for (iea = 0; iea < pasega->paseg->cea; iea++) {
            if (pasega->tLocal <= pasega->paseg->aea[iea].tLocal)
                break;
        }
        pasega->iea = iea;
        return;
    }
    for (iea--;; iea--) {
        if (iea < 0 || pasega->paseg->aea[iea].tLocal <= pasega->tLocal)
            goto found;
    }
found:
    pasega->iea = iea + 1;
}
