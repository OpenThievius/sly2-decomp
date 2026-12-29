/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoClue;

CLASSINFO *PclassinfoClue(void) {
    return &g_classinfoClue;
}
