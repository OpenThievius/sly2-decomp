/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoGoalFollowRoute;

CLASSINFO *PvtGetCidBE(void) {
    return &g_classinfoGoalFollowRoute;
}
