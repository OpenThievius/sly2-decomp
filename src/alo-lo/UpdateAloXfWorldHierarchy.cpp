// SPDX-License-Identifier: GPL-3.0-or-later
#include "alo.h"

extern "C" {
void UpdateAloXfWorld(SO *pso);

void UpdateAloXfWorldHierarchy(ALO *palo)
{
    UpdateAloXfWorld(palo);
    for (LO *plo = (LO *)palo->dlChild.head; plo != palo->ploChildEnd; plo = plo->ploNext) {
        plo->UpdateXfWorldHierarchy();
    }
}
}
