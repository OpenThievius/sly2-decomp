// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
extern "C" {
extern char g_sw[];
SO *PsoFromLo(SO *);
void UpdateSwPox(void *, void *, void *, int);
void MarkSoOxaDirty(SO *pso);
}
extern "C" void func_00204F78(SO *pso, SO *psoOther, int fAdd)
{
    SO *ancestor = PsoFromLo(psoOther);
    while (ancestor && !ancestor->poxa)
        ancestor = ancestor->psoParent;
    OXA *pox = pso->poxa;
    if (pox != 0 && ancestor != 0 && ancestor->poxa != 0)
        UpdateSwPox(g_sw, pox, ancestor->poxa, fAdd ? 1 : 2);
    MarkSoOxaDirty(pso);
}
