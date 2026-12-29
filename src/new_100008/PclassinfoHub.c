/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoHub;

CLASSINFO *PclassinfoHub(void) {
    return &g_classinfoHub;
}
