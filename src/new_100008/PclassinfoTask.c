/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoTask;

CLASSINFO *PclassinfoTask(void) {
    return &g_classinfoTask;
}
