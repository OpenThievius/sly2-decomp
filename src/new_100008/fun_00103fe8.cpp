// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct ALO;
extern "C" void func_00206820(ALO *);

extern "C" CRef func_00103FE8(ALO *palo, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00206820(palo);
    return ref;
}

