// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"
extern char g_vtableSo[]; /* SO's vtable (class 48): the first constructor of the chain stores it */
extern char g_vtableBentley[]; /* the vtable this class stores last */
void *NewBentley(void)
{
    NEWSO *pobject = (NEWSO *)__builtin_new(0x1880);
    pobject->basic.pvtbl = g_vtableSo;
    pobject->basic.field_0x0 = 0;
    pobject->basic.psidebag = 0;
    __7GLOBSET(&pobject->globset);
    pobject->field_0x174 = 0;
    pobject->basic.pvtbl = g_vtableBentley;
    return pobject;
}
