/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoTarmiss;

CLASSINFO *PclassinfoTarmiss(void) {
    return &g_classinfoTarmiss;
}
