#include "sly2.h"
#include "bytes8.h"
/* the first 16 bytes of a PALETTE, copied as two doublewords */
struct PALETTEHEADER { BYTES8 h0; BYTES8 h1; };
#include "palette.h"
#include "rgba.h"
extern "C" void FilterColorRgba8_1ed278(RGBA *);
extern "C" PALETTE *CopyPaletteHeader(PALETTE *ppaletteDst, PALETTE *ppaletteSrc)
{
    PALETTEHEADER *pheaderDst = (PALETTEHEADER *)ppaletteDst;
    PALETTEHEADER *pheaderSrc = (PALETTEHEADER *)ppaletteSrc;
    pheaderDst[0] = pheaderSrc[0];
    unsigned *pdwColor = ppaletteDst->pdata;
    for (; pdwColor < ppaletteDst->pdata + ppaletteDst->cword; pdwColor++)
        FilterColorRgba8_1ed278((RGBA *)pdwColor);
    ppaletteDst->cqw = ((unsigned)ppaletteDst->cword * 4 + 0xF) >> 4;
    return ppaletteDst;
}
