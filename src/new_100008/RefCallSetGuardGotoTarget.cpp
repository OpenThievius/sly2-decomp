// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct LO;
struct BASIC;
extern "C" const ARGTYPES<2> RO_002A3B78;
extern "C" void SetGuardGotoTarget(BASIC *, LO *ptarget, QW posTarget);

extern "C" CRef RefCallSetGuardGotoTarget(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3B78;
    LO *ptarget;
    VECTOR posTarget;
    RefSetArgsFromSplice(2, args, &aotyp, &ptarget, &posTarget);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetGuardGotoTarget(object, ptarget, *(QW *)&posTarget);
    return ref;
}
