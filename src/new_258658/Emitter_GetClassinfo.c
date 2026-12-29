/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

extern u8 g_classinfoEmitter[];

u8 *Emitter_GetClassinfo(void) {
    return g_classinfoEmitter;
}
