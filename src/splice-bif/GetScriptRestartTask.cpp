// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "sw.h"

extern SW g_sw;
extern "C" CRef *ConstructScriptValueObject(CRef *, BASIC *);

// Script built-in: the task a restart goes back to.
extern "C" CRef *GetScriptRestartTask(CRef *result)
{
    ConstructScriptValueObject(result, (BASIC *)g_sw.ptaskRestart);
    return result;
}
