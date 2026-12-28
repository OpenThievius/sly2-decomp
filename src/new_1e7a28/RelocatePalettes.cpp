// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "palette.h"
#include "rgba.h"
extern "C" int g_cpalette;
extern "C" PALETTE *g_apalette;
extern "C" int g_cbmp;
extern "C" MATERIAL *g_abmp;
extern "C" void FilterColorRgba8_1ed278(RGBA *);

extern "C" void RelocatePalettes(int dpv)
{
    for (int ipalette = 0; ipalette < g_cpalette; ipalette++) {
        PALETTE *ppalette = &g_apalette[ipalette];
        if (ppalette->kind == 1) {
            ppalette->pdata = (unsigned *)(dpv + (sptr)ppalette->pdata);
            for (unsigned *pdwColor = ppalette->pdata; pdwColor < ppalette->pdata + ppalette->cword; pdwColor++)
                FilterColorRgba8_1ed278((RGBA *)pdwColor);
        }
    }
    if (g_cbmp > 0) {
        int cmaterial = g_cbmp;
        MATERIAL *pmaterial = g_abmp;
        do {
            cmaterial--;
            if (pmaterial->kind == 1)
                pmaterial->pdata = dpv + pmaterial->pdata;
            pmaterial++;
        } while (cmaterial != 0);
    }
}
