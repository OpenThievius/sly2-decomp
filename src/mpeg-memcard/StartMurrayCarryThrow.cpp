// SPDX-License-Identifier: GPL-3.0-or-later
// Script operation 0x57: puts Murray in state 0xF.
#include "murray.h"
extern "C" void SetMurrayState(MURRAY *pmurray, int state);

extern "C" void StartMurrayCarryThrow(void *pmurray)
{
    SetMurrayState((MURRAY *)pmurray, MURRAYS_CarryThrow);
}
