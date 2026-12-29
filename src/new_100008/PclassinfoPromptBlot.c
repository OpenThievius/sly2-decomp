/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoPromptBlot;

CLASSINFO *PclassinfoPromptBlot(void) {
    return &g_classinfoPromptBlot;
}
