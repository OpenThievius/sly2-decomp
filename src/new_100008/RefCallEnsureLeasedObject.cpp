// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct CLONEPOOL;
struct LO;
extern "C" LO *EnsureLeasedObject(CLONEPOOL *ppool);

extern "C" CRef RefCallEnsureLeasedObject(CLONEPOOL *ppool, int count, CRef *args)
{
    CRef ref = RefSetArgsFromSplice(0, args, 0);
    ref.SetBasic((BASIC *)EnsureLeasedObject(ppool));
    return ref;
}

