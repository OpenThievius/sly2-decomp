// SPDX-License-Identifier: GPL-3.0-or-later
#include "ee.h"
unsigned int func_00254BC0(int mode)
{
    unsigned int result = 0;
    switch (mode) {
    case 0:
        while (EE_REGISTER(volatile int, 0x10002010) < 0) {
        }
        result = 0;
        break;
    case 1:
        result = EE_REGISTER(volatile unsigned int, 0x10002010) >> 31;
        break;
    }
    return result;
}
