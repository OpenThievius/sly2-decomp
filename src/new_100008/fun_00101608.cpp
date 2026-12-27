// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void func_001F82B8(BASIC *, int, void *);
extern const ARGTYPES<2> RO_002A3A90;

extern "C" CRef func_00101608(BASIC *object, int count, CRef *args)
{
    ARGTYPES<2> aotyp = RO_002A3A90;
    VECTOR vec;
    int oid;
    RefSetArgsFromSplice(2, args, &aotyp, &oid, &vec);
    CRef result;
    result.SetTag(TAGK_Void);
    func_001F82B8(object, oid, &vec);
    return result;
}
