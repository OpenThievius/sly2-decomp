// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" BASIC *SpawnSwHitFx(BASIC *, int kind, QW pos, int);
extern const ARGTYPES<3> RO_002A3F20;
extern "C" CRef func_0010BFF8(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3F20;
    int kind, arg;
    VECTOR pos;
    CRef ref = RefSetArgsFromSplice(3, args, &aotyp, &kind, &pos, &arg);
    ref.SetBasic(SpawnSwHitFx(object, kind, *(QW *)&pos, arg));
    return ref;
}
