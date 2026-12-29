/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoCoin;

CLASSINFO *PclassinfoCoin(void) {
    return &g_classinfoCoin;
}
