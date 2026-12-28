// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" BASIC *PhitfxSpawn(BASIC *, QW, int);
extern const ARGTYPES<2> RO_002A3F68;
extern "C" CRef RefCallPhitfxSpawn(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3F68;
    VECTOR position;
    int arg;
    CRef ref = RefSetArgsFromSplice(2, args, &aotyp, &position, &arg);
    ref.SetBasic(PhitfxSpawn(object, *(QW *)&position, arg));
    return ref;
}
