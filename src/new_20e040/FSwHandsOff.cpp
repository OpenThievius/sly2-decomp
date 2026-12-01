// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
extern "C" s32 FSwHandsOff(SW *psw)
{
    return psw->chandsOff > 0;
}
