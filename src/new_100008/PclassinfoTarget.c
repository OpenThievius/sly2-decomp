/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoTarget;

CLASSINFO *PclassinfoTarget(void) {
    return &g_classinfoTarget;
}
