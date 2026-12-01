// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
extern "C" s32 FSwBinocActive(SW *psw)
{
    return psw->cbinoc > 0;
}
