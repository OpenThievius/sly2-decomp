// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
extern "C" int FIsGuardInSgs(STEPGUARD *pguard, int sgs);
extern "C" int FIsGuardInvulnerable(STEPGUARD *guard)
{
    if (guard->fDown || guard->fInvulnerable) return 1;
    return FIsGuardInSgs(guard, 0x2A) != 0;
}
