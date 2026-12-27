// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "act.h"

/* the look-at act forgets its target */
void FUN_0012D210(ACT2 *pact)
{
    pact->ploTarget = 0;
    pact->fTracking = 0;
}
