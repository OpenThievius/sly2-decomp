// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void XfRef_SetGoalPointWorld(BASIC *, int, int, QW);
extern const ARGTYPES<3> RO_002A3F90;

extern "C" CRef RefCallXfRefSetGoalPointWorld(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3F90;
    int xfk, priority;
    VECTOR position;
    RefSetArgsFromSplice(3, args, &aotyp, &xfk, &priority, &position);
    CRef ref;
    ref.SetTag(TAGK_Void);
    XfRef_SetGoalPointWorld(object, xfk, priority, *(QW *)&position);
    return ref;
}
