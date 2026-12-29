/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoBomb;

CLASSINFO *PclassinfoBomb(void) {
    return &g_classinfoBomb;
}
