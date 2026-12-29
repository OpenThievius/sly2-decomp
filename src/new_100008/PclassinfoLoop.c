/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoLoop;

CLASSINFO *PclassinfoLoop(void) {
    return &g_classinfoLoop;
}
