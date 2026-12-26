#include "asega.h"
#include "asegeventtable.h"

extern "C" void UpdateAsegaIeaCur__FP5ASEGA(ASEGA *pasega)
{
    int cea = PtableOf(pasega)->cea;
    if (cea == 0)
        return;
    int iea = cea;
    if (pasega->svtLocal >= 0.0f) {
        for (iea = 0; iea < PtableOf(pasega)->cea; iea++) {
            if (pasega->tLocal <= PtableOf(pasega)->aea[iea].tLocal)
                break;
        }
        pasega->iea = iea;
        return;
    }
    for (iea--;; iea--) {
        if (iea < 0 || PtableOf(pasega)->aea[iea].tLocal <= pasega->tLocal)
            goto found;
    }
found:
    pasega->iea = iea + 1;
}
