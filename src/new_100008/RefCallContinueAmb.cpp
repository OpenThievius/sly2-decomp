// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct AMB;
extern "C" void ContinueAmb(AMB *);

extern "C" CRef RefCallContinueAmb(AMB *amb, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    ContinueAmb(amb);
    return ref;
}

