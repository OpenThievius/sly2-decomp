/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoScript;

CLASSINFO *PclassinfoScript(void) {
    return &g_classinfoScript;
}
