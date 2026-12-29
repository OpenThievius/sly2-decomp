// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
extern "C" LO *PloCloneLo(LO *, SO *);

extern "C" void CloneAloHierarchy(SO *palo, SO *paloBase)
{
    palo->Slot41(paloBase);
    for (LO *plo = (LO *)paloBase->dlChild.head; plo != paloBase->ploChildEnd; plo = plo->ploNext) {
        if ((plo->grfo & (1UL << 57)) == 0)
            PloCloneLo(plo, palo);
    }
}
