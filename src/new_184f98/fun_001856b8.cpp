// SPDX-License-Identifier: GPL-3.0-or-later
#include "m2c_macros.h"

// Empties the plane list (its first word, the count).
extern "C" void func_001856B8(s32 arg0, s32 *arg1) {
    *arg1 = 0;
}
