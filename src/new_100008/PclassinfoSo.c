/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoSo;

CLASSINFO *PclassinfoSo(void) {
    return &g_classinfoSo;
}
