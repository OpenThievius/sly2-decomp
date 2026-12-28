// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "pzo_hide.h"
#include "refsplice.h"

struct BUTTON;
extern "C" void func_00181780(BUTTON *pbutton);

extern "C" CRef RefGrab_Trigger(GRAB *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00181780((BUTTON *)object);
    return ref;
}
