// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
extern "C" BASIC *PhandleNewAloPart(BASIC *, int);

extern "C" CRef RefCallPhandleNewAloPart(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &oid);
    ref.SetBasic(PhandleNewAloPart(object, oid));
    return ref;
}
