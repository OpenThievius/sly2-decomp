// SPDX-License-Identifier: GPL-3.0-or-later
#include "gadgetobj.h"

struct SO;
extern "C" void RemoveSoLoHierarchy(SO *pso);
extern "C" void RetractSmaRef(SMA **);

extern "C" void RemoveGadgetObjLoHierarchy(GADGETOBJ *gadget)
{
    RemoveSoLoHierarchy(gadget);
    gadget->SetState(-1);
    RetractSmaRef(&gadget->psma);
}
