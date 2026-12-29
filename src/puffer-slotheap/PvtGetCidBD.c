/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoGoalFlee;

CLASSINFO *PvtGetCidBD(void) {
    return &g_classinfoGoalFlee;
}
