// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
struct SW;
extern "C" {
extern SW g_sw;
LO *PsoFromLo(LO *plo);
void UpdateSwPox(SW *psw, OXA *poxa, OXA *poxaOther, s32 mode);
void MarkSoOxaDirty(SO *pso);
}
extern "C" void UpdateStepPoxLink(SO *pso, SO *psoOther, int fAdd)
{
    SO *ancestor = (SO *)PsoFromLo(psoOther);
    while (ancestor && !ancestor->poxa)
        ancestor = ancestor->psoParent;
    OXA *pox = pso->poxa;
    if (pox != 0 && ancestor != 0 && ancestor->poxa != 0)
        UpdateSwPox(&g_sw, pox, ancestor->poxa, fAdd ? 1 : 2);
    MarkSoOxaDirty(pso);
}
