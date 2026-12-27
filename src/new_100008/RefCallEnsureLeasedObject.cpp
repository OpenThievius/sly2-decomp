// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct CLONEPOOL;
extern "C" BASIC *EnsureLeasedObject(CLONEPOOL *);

extern "C" CRef RefCallEnsureLeasedObject(CLONEPOOL *ppool, int count, CRef *args)
{
    CRef ref = RefSetArgsFromSplice(0, args, 0);
    ref.SetBasic(EnsureLeasedObject(ppool));
    return ref;
}

