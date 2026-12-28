// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct JSG;
extern "C" void AddJsgSimpleWalkOn(JSG *);

extern "C" CRef RefAddJsgEvent25(JSG *jsg, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    AddJsgSimpleWalkOn(jsg);
    return ref;
}

