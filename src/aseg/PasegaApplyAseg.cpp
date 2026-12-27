// SPDX-License-Identifier: GPL-3.0-or-later
#include "asega.h"

extern "C" void ApplyAseg(ASEG *, ALO *, float, float, int, ASEGA **);

extern "C" ASEGA *PasegaApplyAseg(ASEG *paseg, ALO *paloRoot, float tLocal, float svtLocal, int grfapl)
{
    ASEGA *pasega;
    ApplyAseg(paseg, paloRoot, tLocal, svtLocal, grfapl, &pasega);
    return pasega;
}
