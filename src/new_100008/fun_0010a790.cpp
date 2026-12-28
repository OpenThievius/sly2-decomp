// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void func_00141968(BASIC *, QW, float, float);
extern const ARGTYPES<3> RO_002A3EA0;
extern "C" CRef func_0010A790(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3EA0;
    VECTOR target;
    float gravity, gain;
    RefSetArgsFromSplice(3, args, &aotyp, &target, &gravity, &gain);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_00141968(object, *(QW *)&target, gravity, gain);
    return ref;
}
