// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "runblend.h"

extern "C" void ResetRunBlendFootsteps(RUNBLEND *prunbl)
{
    prunbl->afDown[1] = 0;
    prunbl->afDown[0] = 0;
}
