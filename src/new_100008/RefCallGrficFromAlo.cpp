// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct SO;
extern "C" int GrficFromAlo(SO *, int grftak);

extern "C" CRef RefCallGrficFromAlo(SO *palo, int count, CRef *args)
{
    int aotyp[1] = {0x1011};
    int grftak;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &grftak);
    ref.SetS32(GrficFromAlo(palo, grftak));
    return ref;
}
