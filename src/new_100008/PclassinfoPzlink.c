/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoPzlink;

CLASSINFO *PclassinfoPzlink(void) {
    return &g_classinfoPzlink;
}
