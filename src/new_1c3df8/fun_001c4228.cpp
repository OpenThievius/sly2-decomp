// SPDX-License-Identifier: GPL-3.0-or-later
#include "po.h"

// Sends splice event 12 with the addresses of the two ends of a heal range
extern "C" void func_001C4228(PO *ppo, int healMin, int healMax)
{
    int *args[2];
    args[0] = &healMin;
    args[1] = &healMax;
    ppo->HandleSpliceEvent(12, 0, 2, (sptr)args, 0);
}
