// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "jt.h"
#include "refsplice.h"
extern "C" s32 func_001424D0(struct JT *pjt);

extern "C" CRef func_0010AB88(JT *object, int count, CRef *args)
{
    CRef ref = RefSetArgsFromSplice(0, args, 0);
    ref.SetBool(func_001424D0(object) != 0);
    return ref;
}

