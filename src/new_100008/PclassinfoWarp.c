/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoWarp;

CLASSINFO *PclassinfoWarp(void) {
    return &g_classinfoWarp;
}
