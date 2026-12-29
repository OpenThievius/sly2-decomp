/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoRov;

CLASSINFO *PclassinfoRov(void) {
    return &g_classinfoRov;
}
