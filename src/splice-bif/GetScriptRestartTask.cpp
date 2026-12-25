// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "sw.h"

extern SW B_003DD490;
extern "C" CRef *ConstructScriptValueObject(CRef *, BASIC *);

// Script built-in: the task a restart goes back to.
extern "C" CRef *GetScriptRestartTask(CRef *result)
{
    ConstructScriptValueObject(result, (BASIC *)B_003DD490.ptaskRestart);
    return result;
}
