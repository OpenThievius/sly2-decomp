// SPDX-License-Identifier: GPL-3.0-or-later
#include "cm.h"
extern "C" void ActivateCplcy(CPLCY *self, int fActive, void *pv)
{
    self->active = fActive;
    self->savedNearClip = g_cm.sNearClip;
    self->savedRadFovTarget = g_cm.radFovTarget;
}
