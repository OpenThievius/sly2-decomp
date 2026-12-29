/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoGuardSpawner;

CLASSINFO *PclassinfoGuardSpawner(void) {
    return &g_classinfoGuardSpawner;
}
