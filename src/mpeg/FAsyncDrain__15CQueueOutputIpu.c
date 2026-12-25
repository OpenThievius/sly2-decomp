// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"

/* Whether a drain goes on after the write: the IPU's DMA reads the data in place, so the queue holds it until it is released. */
s32 FAsyncDrain__15CQueueOutputIpu(void) {
    return 1;
}
