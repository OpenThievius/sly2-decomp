// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct CLONEPOOL;
extern "C" int FCanLease(CLONEPOOL *);

extern "C" CRef RefCallFCanLease(CLONEPOOL *ppool, int count, CRef *args)
{
    CRef ref = RefSetArgsFromSplice(0, args, 0);
    ref.SetBool(FCanLease(ppool) != 0);
    return ref;
}
