/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "classinfo.h"

extern CLASSINFO g_classinfoStepguard;

CLASSINFO *PclassinfoStepguard(void) {
    return &g_classinfoStepguard;
}
