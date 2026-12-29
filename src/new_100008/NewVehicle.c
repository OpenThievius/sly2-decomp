// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern char g_vtableVehicle[];
extern char g_vtableSo[]; /* SO's vtable (class 48): the first constructor of the chain stores it */

void *NewVehicle(void)
{
    NEWSO598 *pobject = (NEWSO598 *)__builtin_new(0x5D0);
    pobject->so.basic.pvtbl = g_vtableSo;
    pobject->so.basic.field_0x0 = 0;
    pobject->so.basic.psidebag = 0;
    __7GLOBSET(&pobject->so.globset);
    pobject->so.field_0x174 = 0;
    pobject->so.basic.pvtbl = g_vtableVehicle;
    pobject->field_0x598 = 0;
    return pobject;
}
