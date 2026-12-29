/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoCm;

CLASSINFO *PclassinfoCm(void) {
    return &g_classinfoCm;
}
