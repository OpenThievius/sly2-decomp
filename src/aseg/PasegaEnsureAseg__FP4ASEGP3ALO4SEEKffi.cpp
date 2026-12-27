// SPDX-License-Identifier: GPL-3.0-or-later
struct ASEG;
struct ALO;
enum SEEK { SEEK_dummy };
struct ASEGA;

void EnsureAseg(ASEG *, ALO *, SEEK, float, float, int, ASEGA **);

ASEGA *PasegaEnsureAseg(ASEG *paseg, ALO *paloRoot, SEEK seek, float t, float svt, int grfapl)
{
    ASEGA *pasega;
    EnsureAseg(paseg, paloRoot, seek, t, svt, grfapl, &pasega);
    return pasega;
}
