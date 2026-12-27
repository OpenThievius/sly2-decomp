// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "sly2.h"
#include "rip.h"
#include "oxa.h"
extern SW B_003DD490;

extern "C" {
struct SO;
void func_001F4BA8(SO *pso);
}

/* Copies the owner's bounds into its contact record and marks the world's axis lists out of order. */
extern "C" void CopyBoundsToContactRecord(RIPG *owner)
{
    *(QW *)owner->poxa->aMin = owner->boundsMin;
    *(QW *)owner->poxa->aMax = owner->boundsMax;
    owner->poxa->posCenter = owner->boundsCenter;
    owner->poxa->sRadius = owner->boundsRadius;
    B_003DD490.fAaoxDirty = 1;
    func_001F4BA8(owner);
}
