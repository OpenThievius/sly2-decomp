// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "refsplice.h"
struct SAA;
extern "C" SAA *func_001F8198(SO *pso, int key);

extern "C" CRef RefCallPsaaFindAlo(LO *lo, int count, CRef *args)
{
    int aotyp[1] = {6};
    int key;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &key);
    ref.SetBasic((BASIC *)func_001F8198((SO *)lo, key));
    return ref;
}
