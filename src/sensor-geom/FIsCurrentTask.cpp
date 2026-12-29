// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"

extern SW g_sw;
extern "C" s32 FIsCurrentTask(struct TASK *p) {
    return g_sw.ptaskCurrent == p;
}
