/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoSma;

CLASSINFO *PclassinfoSma(void) {
    return &g_classinfoSma;
}
