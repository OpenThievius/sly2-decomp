// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
struct SLY;
extern "C" void SetJtSurfaceProbes(SLY *psly, QW pos0, QW pos1, QW pos2);
extern const ARGTYPES<3> RO_002A3F08;
extern "C" CRef func_0010B618(BASIC *object, int count, CRef *args)
{
    ARGTYPES<3> aotyp = RO_002A3F08;
    VECTOR firstVector, secondVector, thirdVector;
    RefSetArgsFromSplice(3, args, &aotyp, &firstVector, &secondVector, &thirdVector);
    CRef ref;
    ref.SetTag(TAGK_Void);
    SetJtSurfaceProbes((SLY *)object, *(QW *)&firstVector, *(QW *)&secondVector, *(QW *)&thirdVector);
    return ref;
}
