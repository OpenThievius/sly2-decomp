/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoRip;

CLASSINFO *PclassinfoPripg(void) {
    return &g_classinfoRip;
}
