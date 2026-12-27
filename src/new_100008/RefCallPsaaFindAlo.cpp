// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "refsplice.h"
extern "C" BASIC *func_001F8198(LO *, int key);

extern "C" CRef RefCallPsaaFindAlo(LO *lo, int count, CRef *args)
{
    int aotyp[1] = {6};
    int key;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &key);
    ref.SetBasic(func_001F8198(lo, key));
    return ref;
}
