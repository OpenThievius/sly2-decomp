// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct AMB;
extern "C" void PauseAmb(AMB *);

extern "C" CRef RefCallPauseAmb(AMB *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    PauseAmb(object);
    return refResult;
}
