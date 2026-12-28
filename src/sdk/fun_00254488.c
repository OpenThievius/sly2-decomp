// SPDX-License-Identifier: GPL-3.0-or-later
#include "ee.h"
extern void WaitIpuCommand(int);
void func_00254488(int arg0)
{
    if ((EE_REGISTER(volatile unsigned int, 0x10002010) & 0x80004000) == 0x80000000) {
        WaitIpuCommand(arg0);
    }
}
