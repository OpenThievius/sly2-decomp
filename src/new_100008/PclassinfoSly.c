/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoSly;

CLASSINFO *PclassinfoSly(void) {
    return &g_classinfoSly;
}
