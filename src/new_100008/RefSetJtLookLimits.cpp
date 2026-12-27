// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<3> RO_002A3EC0;
extern "C" void SetJtLookLimits(BASIC *, VECTOR *, VECTOR *, VECTOR *);

CRef RefSetJtLookLimits(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3EC0;
    VECTOR arg1, arg2, arg3;
    RefSetArgsFromSplice(3, args, &aotyp, &arg1, &arg2, &arg3);
    CRef result;
    result.SetTag(TAGK_Void);
    SetJtLookLimits(object, &arg1, &arg2, &arg3);
    return result;
}
