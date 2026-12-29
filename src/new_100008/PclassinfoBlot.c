/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoBlot;

CLASSINFO *PclassinfoBlot(void) {
    return &g_classinfoBlot;
}
