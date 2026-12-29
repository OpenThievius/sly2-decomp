/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoFragile;

CLASSINFO *PclassinfoFragile(void) {
    return &g_classinfoFragile;
}
