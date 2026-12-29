/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "libcstate.h"
extern "C" {
extern LIBCSTATE *g_preent;
s32 rand(void) {
    s32 next = (g_preent->randomSeed * 0x41C64E6D) + 0x3039;
    g_preent->randomSeed = next;
    return next & 0x7FFFFFFF;
}
}
