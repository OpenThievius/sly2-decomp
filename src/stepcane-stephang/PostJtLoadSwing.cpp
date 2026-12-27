// SPDX-License-Identifier: GPL-3.0-or-later
struct ALO;
struct ASEGBL;
extern "C" {
void EnsureAsegBlendDynamic(ALO *, int, int, void *, int, const int *, const int *, ASEGBL **);
}

/* builds the blend of the swing's three entries at agSwing, 12 bytes each: a weight, then the segment */
extern "C" void PostJtLoadSwing(ALO *palo, float *agSwing, ASEGBL **ppasegbl)
{
    ASEGBL *pasegbl;
    EnsureAsegBlendDynamic(palo, 3 * sizeof(float), 3, agSwing, 0, 0, 0, &pasegbl);
    if (ppasegbl != 0) *ppasegbl = pasegbl;
}
