/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoCrv;

CLASSINFO *PclassinfoCrv(void) {
    return &g_classinfoCrv;
}
