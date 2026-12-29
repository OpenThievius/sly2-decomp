/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoJumper;

CLASSINFO *PclassinfoJumper(void) {
    return &g_classinfoJumper;
}
