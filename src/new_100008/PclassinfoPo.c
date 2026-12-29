/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoPo;

CLASSINFO *PclassinfoPo(void) {
    return &g_classinfoPo;
}
