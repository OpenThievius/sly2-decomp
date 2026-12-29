// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "refsplice.h"
struct SAA;
extern "C" SAA *PsaaFindAlo(SO *pso, int key);

extern "C" CRef RefCallPsaaFindAlo(LO *lo, int count, CRef *args)
{
    int aotyp[1] = {6};
    int key;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &key);
    ref.SetBasic((BASIC *)PsaaFindAlo((SO *)lo, key));
    return ref;
}
