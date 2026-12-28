// SPDX-License-Identifier: GPL-3.0-or-later
#include "gadgetobj.h"
extern "C" {
struct SO;
void AddSoLoHierarchy(SO *pso);
void ReplaceSma(SM *, GADGETOBJ *, s32, s32, SMA **);
/* the gadget object's state machine, if it has one, is applied once its hierarchy is in */
void AddGadgetObjLoHierarchy(GADGETOBJ *gadget) {
    AddSoLoHierarchy(gadget);
    SM *psm = gadget->psm;
    if (psm != 0) {
        ReplaceSma(psm, gadget, -1, 0, &gadget->psma);
    }
}
}
