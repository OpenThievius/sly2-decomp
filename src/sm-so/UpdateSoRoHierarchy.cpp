// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
extern "C" {
struct BASIC;
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void UpdateSoRo(SO *);
void UpdateSoRoHierarchy(SO *pso) {
    UpdateSoRo(pso);
    for (LO *plo = (LO *)pso->dlChild.head; plo != pso->ploChildEnd; plo = plo->ploNext) {
        if (FIsBasicDerivedFrom(plo, CID_SO) != 0) {
            UpdateSoRoHierarchy((SO *)plo);
        }
    }
}
}
