/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "rip.h"

/* Counts one more user of the effect; ReleaseEffect takes it back. */
void AddRipRef__FP3RIP(struct RIP *effect) {
    effect->cref += 1;
}
