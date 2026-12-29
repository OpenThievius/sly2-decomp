// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "sly2.h"
#include "rip.h"
#include "oxa.h"
extern SW g_sw;

extern "C" {
struct SO;
void UnqueueSoOxaRecalc(SO *pso);
}

/* Copies the owner's bounds into its contact record and marks the world's axis lists out of order. */
extern "C" void CopyBoundsToContactRecord(RIPG *owner)
{
    *(QW *)owner->poxa->aMin = owner->boundsMin;
    *(QW *)owner->poxa->aMax = owner->boundsMax;
    owner->poxa->posCenter = owner->boundsCenter;
    owner->poxa->sRadius = owner->boundsRadius;
    g_sw.fAaoxDirty = 1;
    UnqueueSoOxaRecalc(owner);
}
