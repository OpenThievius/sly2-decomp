// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
extern "C" void ClearPadSelectFlags(s32 grfusr);

/* the grfusr bit held while the world has the hands off */
#define GRFUSR_SW_HANDS_OFF 0x4

extern "C" void DecrementSwHandsOff__FP2SW(SW *sw)
{
    if (--sw->chandsOffSw == 0) {
        ClearPadSelectFlags(GRFUSR_SW_HANDS_OFF);
    }
}
