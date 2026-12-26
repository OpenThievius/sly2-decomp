// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void EnsureOptionClq(BASIC *, int, void *);
extern const ARGTYPES<2> RO_002A3A48;

extern "C" CRef RefCallEnsureOptionClq(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A48;
    VECTOR vec;
    int oid;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &vec);
    CRef ref;
    ref.SetTag(TAGK_Void);
    EnsureOptionClq(object, oid, &vec);
    return ref;
}
