// SPDX-License-Identifier: GPL-3.0-or-later
// Script operation 0x57: puts Murray in state 0xF.
#include "murray.h"
extern "C" void SetMurrayState(void *pmurray, int state);

extern "C" void func_001B9880(void *pmurray)
{
    SetMurrayState(pmurray, MURRAYS_CarryThrow);
}
