// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_001F8A78(BASIC *, int, int, QW);
extern const ARGTYPES<3> RO_002A3F90;
CRef RefCallXfRefSetGoalPointWorld(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3F90;
    int a, b;
    VECTOR vec;
    RefSetArgsFromSplice(3, args, &aotyp, &a, &b, &vec);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    func_001F8A78(object, a, b, *(QW *)&vec);
    return refResult;
}
