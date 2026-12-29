/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoLo;

CLASSINFO *PclassinfoLo(void) {
    return &g_classinfoLo;
}
