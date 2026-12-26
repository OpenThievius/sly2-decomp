// SPDX-License-Identifier: GPL-3.0-or-later
#include "sifcommand.h"

extern SifCommandHandler* B_0044EDE4;
extern SifCommandHandler* B_0044EDEC;
void func_0023AE20(int index) {
    if (index < 0) {
        B_0044EDE4[index & 0x7FFFFFFF].function = 0;
    } else {
        B_0044EDEC[index].function = 0;
    }
}
