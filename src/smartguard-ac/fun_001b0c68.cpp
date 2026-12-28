// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotso.h"
#include "asega.h"
extern "C" {
/* handle is the address of an ACT pointer: the act of the animation the call starts, an ASEGA */
void ApplyAsegToHandle(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl, ASEGA **ppasega);
void RemoveSoLoHierarchy(SO *pso);

void func_001B0C68(SLOTSO *pso) {
    RemoveSoLoHierarchy(pso);
    ApplyAsegToHandle(0, 0, 0, 0, 0, &pso->pactAnim);
}
}
