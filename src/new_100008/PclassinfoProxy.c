/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoProxy;

CLASSINFO *PclassinfoProxy(void) {
    return &g_classinfoProxy;
}
