/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoGoalSnapToPoint;

CLASSINFO *PvtGetCidBF(void) {
    return &g_classinfoGoalSnapToPoint;
}
