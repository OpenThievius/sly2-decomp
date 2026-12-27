// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "refsplice.h"
struct CLONEPOOL;
extern "C" LO *PloLeaseCloneObject(CLONEPOOL *, int);

extern "C" CRef RefCallPloLeaseCloneObject(CLONEPOOL *ppool, int count, CRef *args)
{
    CRef ref = RefSetArgsFromSplice(0, args, 0);
    ref.SetBasic(PloLeaseCloneObject(ppool, 0));
    return ref;
}
