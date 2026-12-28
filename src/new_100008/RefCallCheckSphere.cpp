// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" const ARGTYPES<2> RO_002A3BB8;
struct VOLUME;
extern "C" int func_00227D20(VOLUME *pvolume, QW pos, float radius);
extern "C" CRef RefCallCheckSphere(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3BB8;
    VECTOR position;
    float radius;
    CRef ref = RefSetArgsFromSplice(2, args, &aotyp, &position, &radius);
    ref.SetBool(func_00227D20((VOLUME *)object, *(QW *)&position, radius) != 0);
    return ref;
}
