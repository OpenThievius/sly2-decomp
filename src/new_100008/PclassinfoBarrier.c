/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoBarrier;

CLASSINFO *PclassinfoBarrier(void) {
    return &g_classinfoBarrier;
}
