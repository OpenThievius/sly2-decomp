// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void EnsureOptionVector(BASIC *, int, QW);
extern const ARGTYPES<2> RO_002A3A60;

extern "C" CRef RefCallEnsureOptionVector(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A60;
    VECTOR vec;
    int oid;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &vec);
    CRef ref;
    ref.SetTag(TAGK_Void);
    EnsureOptionVector(object, oid, *(QW *)&vec);
    return ref;
}
