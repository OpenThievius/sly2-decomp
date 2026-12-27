// SPDX-License-Identifier: GPL-3.0-or-later
#include "asega.h"

extern "C" void ApplyAseg(ASEG *, ALO *, float, float, int, ASEGA **);

extern "C" void PostAsegLoadCallback(ASEG *paseg, ASEGDEFAULT *pdefault)
{
    ApplyAseg(paseg, 0, pdefault->tLocal, pdefault->svtLocal, pdefault->grfapl, 0);
}
