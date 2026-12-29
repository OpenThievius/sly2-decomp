// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void AddScriptBlockEnd(void *pscript);

extern "C" CRef func_001064C0(BASIC *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddScriptBlockEnd(object);
    return ref;
}

