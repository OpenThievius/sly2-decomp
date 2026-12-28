// SPDX-License-Identifier: GPL-3.0-or-later
#include "so.h"
extern "C" {
extern char B_003DD490[];
SO *func_001A5BF0(SO *);
void UpdateSwPox(void *, void *, void *, int);
void func_001F4BF8(SO *pso);
}
extern "C" void func_00204F78(SO *pso, SO *psoOther, int fAdd)
{
    SO *ancestor = func_001A5BF0(psoOther);
    while (ancestor && !ancestor->poxa)
        ancestor = ancestor->psoParent;
    OXA *pox = pso->poxa;
    if (pox != 0 && ancestor != 0 && ancestor->poxa != 0)
        UpdateSwPox(B_003DD490, pox, ancestor->poxa, fAdd ? 1 : 2);
    func_001F4BF8(pso);
}
