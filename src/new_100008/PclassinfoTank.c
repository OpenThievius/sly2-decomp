/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoTank;

CLASSINFO *PclassinfoTank(void) {
    return &g_classinfoTank;
}
