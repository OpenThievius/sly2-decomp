/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoEpsel;

CLASSINFO *PclassinfoEpsel(void) {
    return &g_classinfoEpsel;
}
