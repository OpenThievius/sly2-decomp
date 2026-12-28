// SPDX-License-Identifier: GPL-3.0-or-later
/* the DMA methods are declared extern "C" under their mangled names: cfont.h brings types.h, whose QW is a typedef, and as
   methods they take a struct QW (P2QW) */
#include "cfont.h"
#include "frm.h"
#include "gifs.h"
struct DMAS;
extern "C" {
void EndDmaCnt__4DMAS(DMAS *dmas);
void AddDmaRefs__4DMASiP2QW(DMAS *dmas, int quadwordCount, QW *data);
void AddDmaCnt__4DMAS(DMAS *dmas);
extern GIFS g_gifsFrame; // the frame's GIF stream
extern FRM *g_2dea4c;   // the frame being built

// Sends the font's bitmap and palette, once per frame for the frame's own stream, and tells whether it did.
int AddFontImagesToFrame(CFONT *font, GIFS *gifs)
{
    int load;
    if (gifs == &g_gifsFrame) {
        unsigned fontBit = 1u << font->fontk;
        unsigned loaded = g_2dea4c->grfFontLoaded;
        load = (loaded & fontBit) == 0;
        g_2dea4c->grfFontLoaded = loaded | fontBit;
    } else
        load = 1;
    if (load) {
        EndDmaCnt__4DMAS(gifs);
        AddDmaRefs__4DMASiP2QW(gifs, font->cbBmp, (QW *)font->pqwBmp);
        AddDmaRefs__4DMASiP2QW(gifs, font->cbBmp2, (QW *)font->pqwBmp2);
        if (font->cbClut != 0) {
            AddDmaRefs__4DMASiP2QW(gifs, font->cbClut, (QW *)font->pqwClut);
            AddDmaRefs__4DMASiP2QW(gifs, font->cbClut2, (QW *)font->pqwClut2);
        }
        AddDmaCnt__4DMAS(gifs);
    }
    return load;
}
}
