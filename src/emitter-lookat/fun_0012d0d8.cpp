// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "act.h"
#include "sly2.h"
extern "C" void func_0012D0D8(ACT1 *pact, QW *ppos, VECTOR *pv)
{
    if (ppos != 0) *ppos = pact->posTarget;
    if (pv != 0) {
        pv->z = 0.0f;
        pv->y = 0.0f;
        pv->x = 0.0f;
    }
}
