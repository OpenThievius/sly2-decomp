// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void func_001E0C98(JSG *);

extern "C" CRef RefAddJsgEvent26(JSG *jsg, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001E0C98(jsg);
    return ref;
}

