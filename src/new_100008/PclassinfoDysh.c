/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoDysh;

CLASSINFO *PclassinfoDysh(void) {
    return &g_classinfoDysh;
}
