/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoPickLoot;

CLASSINFO *PclassinfoPickLoot(void) {
    return &g_classinfoPickLoot;
}
