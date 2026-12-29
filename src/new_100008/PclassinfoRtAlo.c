/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoRtAlo;

CLASSINFO *PclassinfoRtAlo(void) {
    return &g_classinfoRtAlo;
}
