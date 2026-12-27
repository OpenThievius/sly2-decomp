// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SNDSYSTEM;
extern "C" float FFindLevel(SNDSYSTEM *, int id);

extern "C" CRef RefCallDtStream(SNDSYSTEM *psnd, int count, CRef *args)
{
    int aotyp[1] = {0x10};
    int id;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &id);
    ref.SetF32(FFindLevel(psnd, id));
    return ref;
}

