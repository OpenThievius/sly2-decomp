// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct VOLBTN;
extern "C" void func_00149758(VOLBTN *pvolbtn);

extern "C" CRef func_00105628(BASIC *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00149758((VOLBTN *)object);
    return ref;
}

