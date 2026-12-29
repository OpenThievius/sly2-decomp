/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "libcstate.h"
extern "C" {
extern LIBCSTATE *g_preent;
LIBCSTATE *func_002401C8(void) {
    return g_preent;
}
}
