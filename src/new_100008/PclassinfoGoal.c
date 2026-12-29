/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoGoal;

CLASSINFO *PclassinfoGoal(void) {
    return &g_classinfoGoal;
}
