// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
#include "cref_api.h"
struct CRV;
extern "C" QW PosClosestOnCrv(CRV *pcrv, QW pos);
extern "C" CRef RefCallPosClosestOnCrv(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {2};
    VECTOR pos;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &pos);
    SetScriptValueVectorByValue(&ref, PosClosestOnCrv((CRV *)object, *(QW *)&pos));
    return ref;
}
