/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoStep;

CLASSINFO *PclassinfoStep(void) {
    return &g_classinfoStep;
}
