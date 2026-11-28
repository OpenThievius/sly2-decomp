// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "act.h"
struct VEC4 { float x, y, z, w; };
extern "C" void func_0012D0D8(ACT1 *pact, QW *ppos, VEC4 *pv)
{
    if (ppos != 0) *ppos = pact->posTarget;
    if (pv != 0) {
        pv->z = 0.0f;
        pv->y = 0.0f;
        pv->x = 0.0f;
    }
}
