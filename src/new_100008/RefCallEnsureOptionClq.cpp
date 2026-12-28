// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" void EnsureOptionClq(BASIC *object, s32 oid, struct CLQ *value);
extern const ARGTYPES<2> RO_002A3A48;

extern "C" CRef RefCallEnsureOptionClq(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A48;
    VECTOR value;
    int oid;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &value);
    CRef ref;
    ref.SetTag(TAGK_Void);
    EnsureOptionClq(object, oid, (struct CLQ *)&value);
    return ref;
}
