// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "refsplice.h"
extern "C" int FLoHasOid(LO *, int);

extern "C" CRef RefCallFLoHasOid(LO *object, int count, CRef *args)
{
    int aotyp = 6;
    int oid;
    CRef refResult = RefSetArgsFromSplice(1, args, &aotyp, &oid);
    refResult.SetBool(FLoHasOid(object, oid) != 0);
    return refResult;
}

