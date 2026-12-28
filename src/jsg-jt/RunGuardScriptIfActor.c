/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "script.h"

struct STEPGUARD;
void RunGuardScript(struct STEPGUARD *guard, s32 commandArgument);

void RunGuardScriptIfActor(s32 arg, struct STEPGUARD *pguard) {
    if (pguard != 0) {
        RunGuardScript(pguard, arg);
    }
}
