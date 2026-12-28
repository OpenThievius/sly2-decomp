// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "lo.h"
#include "refsplice.h"
#include "asega.h"
extern "C" ASEGA *PasegaFindAlo(void *paloRoot, int oid);

extern "C" CRef RefCallPasegaFindAlo(LO *lo, int count, CRef *args)
{
    int aotyp[1] = {6};
    int oid;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &oid);
    ref.SetBasic(PasegaFindAlo(lo, oid));
    return ref;
}
