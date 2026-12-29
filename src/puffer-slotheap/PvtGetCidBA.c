/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoGoalGoto;

CLASSINFO *PvtGetCidBA(void) {
    return &g_classinfoGoalGoto;
}
