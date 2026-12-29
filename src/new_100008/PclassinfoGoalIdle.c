/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoGoalIdle;

CLASSINFO *PclassinfoGoalIdle(void) {
    return &g_classinfoGoalIdle;
}
