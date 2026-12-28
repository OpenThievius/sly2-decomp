/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "tn.h"

void RemoveAloHierarchy(struct LO *plo);
void SetTnTns__FP2TN3TNS(struct TN *tn, enum TNS tns);

void OnTnRemove(struct TN *tn) {
    RemoveAloHierarchy(tn);
    SetTnTns__FP2TN3TNS(tn, TNS_OFF);
}
