// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
extern "C" void SetPadSelectFlags(s32 grfusr);
extern "C" void IncrementSwHandsOff__FP2SW(SW *sw)
{
    s32 chandsoff = sw->chandsOffSw + 1;
    sw->chandsOffSw = chandsoff;
    if (chandsoff == 1) {
        SetPadSelectFlags(4);
    }
}
