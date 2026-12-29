/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"

extern u8 g_classinfoExplo[];

u8 *Explo_GetClassinfo(void) {
    return g_classinfoExplo;
}
