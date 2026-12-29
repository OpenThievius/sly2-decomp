// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"

extern SW g_sw;
extern "C" s32 FIsCurrentJob(struct JOB *p) {
    return g_sw.pjobCurrent == p;
}
