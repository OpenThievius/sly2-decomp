// SPDX-License-Identifier: GPL-3.0-or-later
#include "factory.h"

extern "C" char g_vtableCameraZone[];

extern "C" void *NewCameraZone(void)
{
    NEWBASIC *pobject = (NEWBASIC *)__builtin_new(0x1C0);
    pobject->pvtbl = g_vtableCameraZone;
    pobject->field_0x0 = 0;
    pobject->psidebag = 0;
    return pobject;
}
