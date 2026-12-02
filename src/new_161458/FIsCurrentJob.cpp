// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"

extern SW B_003DD490;
extern "C" s32 FIsCurrentJob(struct JOB *p) {
    return B_003DD490.pjobCurrent == p;
}
