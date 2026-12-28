// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "pzo_hide.h"
#include "refsplice.h"

extern "C" void Grab_ReleasePlayer(GRAB *);

extern "C" CRef RefGrab_ReleasePlayer(GRAB *object, int count, CRef *args)
{
    RefSetArgsFromSplice(0, args, 0);
    CRef ref;
    ref.SetTag(TAGK_Void);
    Grab_ReleasePlayer(object);
    return ref;
}
