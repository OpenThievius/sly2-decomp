// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" const ARGTYPES<6> RO_002A3FC0;
struct XFREF;
extern "C" void func_001F8BF0(XFREF *ref, s32 arg0, s128 arg1, f32 arg2, f32 arg3, f32 arg4, f32 degrees);

extern "C" CRef RefCallXfRefSetKind16Params(BASIC *object, int count, CRef *args)
{
    ARGTYPES<6> aotyp = RO_002A3FC0;
    int value;
    float first, second, third, degrees;
    VECTOR vector;
    RefSetArgsFromSplice(6, args, &aotyp, &value, &first, &second, &third, &degrees, &vector);
    CRef ref;
    ref.SetTag(TAGK_Void);
    func_001F8BF0((XFREF *)object, value, *(QW *)&vector, first, second, third, degrees);
    return ref;
}
