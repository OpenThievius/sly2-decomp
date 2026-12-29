// SPDX-License-Identifier: GPL-3.0-or-later
#include "rip.h"

/* Ends an effect that is inside its target. */
extern "C" void EndEffect(RIP *effect, int insideTarget) {
    if (insideTarget) RemoveRip(effect);
}
