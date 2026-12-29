/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoBeacon;

CLASSINFO *PclassinfoBeacon(void) {
    return &g_classinfoBeacon;
}
