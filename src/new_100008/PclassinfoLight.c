/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoLight;

CLASSINFO *PclassinfoLight(void) {
    return &g_classinfoLight;
}
