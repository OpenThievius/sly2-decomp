/* SPDX-License-Identifier: GPL-3.0-or-later */
/* PMF8, a constant pointer to member function (PMF, pmf.h) read whole: eight bytes at 4-byte alignment, so the read is an ldl/ldr pair.
   The callers of QueueSwCallback, QueueSwCallbackOnce, CancelSwCallbacks and StartBackgroundJob pass `value` in one register (PMF_ARG,
   pmfarg.h). C and C++. */
#ifndef SLY2_PMF8_H
#define SLY2_PMF8_H
#include "types.h"

struct PMF8 {
    u64 value;
} __attribute__((packed));
#endif
