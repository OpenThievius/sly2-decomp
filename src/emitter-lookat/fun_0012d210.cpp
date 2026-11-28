// SPDX-License-Identifier: GPL-3.0-or-later
// 0x12D210 FUN_0012d210: the look-at act's slot 2 (vtable D_002CA7E0) forgets its target
#include "types.h"
#include "act.h"

void FUN_0012D210(ACT2 *pact)
{
    pact->ploTarget = 0;
    pact->fTracking = 0;
}
