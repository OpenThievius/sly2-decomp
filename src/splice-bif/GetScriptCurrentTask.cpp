// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "sw.h"

extern SW g_sw;
extern "C" CRef *ConstructScriptValueObject(CRef *, BASIC *);

// Script built-in: the current task.
extern "C" CRef *GetScriptCurrentTask(CRef *result)
{
    ConstructScriptValueObject(result, (BASIC *)g_sw.ptaskCurrent);
    return result;
}
