/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoGuardRespawner;

CLASSINFO *PclassinfoGuardRespawner(void) {
    return &g_classinfoGuardRespawner;
}
