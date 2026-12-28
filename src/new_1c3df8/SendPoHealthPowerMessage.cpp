// SPDX-License-Identifier: GPL-3.0-or-later
#include "po.h"

// Sends splice event 12 with the addresses of a health change and a power change
extern "C" void SendPoHealthPowerMessage(PO *ppo, int healthDelta, int powerDelta)
{
    int *args[2];
    args[0] = &healthDelta;
    args[1] = &powerDelta;
    ppo->HandleSpliceEvent(12, 0, 2, (sptr)args, 0);
}
