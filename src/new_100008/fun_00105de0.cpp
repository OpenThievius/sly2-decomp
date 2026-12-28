// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_00170B60(BASIC *, void *);
extern "C" CRef func_00105DE0(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0xA};
    VECTOR payload;
    RefSetArgsFromSplice(1, args, aotyp, &payload);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00170B60(object, &payload);
    return ref;
}
