// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" BASIC *PhitfxSpawn(BASIC *, QW, int);
extern const ARGTYPES<2> RO_002A3F68;
CRef RefCallPhitfxSpawn(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3F68;
    VECTOR vec;
    int arg;
    CRef ref = RefSetArgsFromSplice(2, args, &aotyp, &vec, &arg);
    BASIC *spawned = PhitfxSpawn(object, *(QW *)&vec, arg);
    ref.SetBasic(spawned);
    return ref;
}
