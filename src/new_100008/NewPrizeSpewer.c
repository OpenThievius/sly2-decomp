// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern char g_vtablePrizeSpewer[];
extern char g_vtableSo[]; /* SO's vtable (class 48): the first constructor of the chain stores it */

void *NewPrizeSpewer(void)
{
    NEWSO *pobject = (NEWSO *)__builtin_new(0x170);
    pobject->basic.pvtbl = g_vtableSo;
    pobject->basic.field_0x0 = 0;
    pobject->basic.psidebag = 0;
    __7GLOBSET(&pobject->globset);
    pobject->basic.pvtbl = g_vtablePrizeSpewer;
    return pobject;
}
