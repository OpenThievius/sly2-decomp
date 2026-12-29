/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoJob;

CLASSINFO *PclassinfoJob(void) {
    return &g_classinfoJob;
}
