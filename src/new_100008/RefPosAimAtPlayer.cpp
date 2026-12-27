// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;

extern "C" CRef *SetScriptValueVectorByValue(CRef *, QW);
extern "C" QW PosAimAtPlayer(BASIC *, QW);
extern "C" CRef RefPosAimAtPlayer(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {2};
    VECTOR pos;
    CRef result = RefSetArgsFromSplice(1, args, aotyp, &pos);
    SetScriptValueVectorByValue(&result, PosAimAtPlayer(object, *(QW *)&pos));
    return result;
}
