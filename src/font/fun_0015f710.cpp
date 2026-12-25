#include "sly2.h"
#include "cfont.h"
#include "bmp.h"
#include "fontf.h"
#include "gifs.h"
extern "C" void CFontBrx_Register(CFONT *);
extern "C" int AllocZpr(void *, int);
extern "C" void BuildBmpTex0__FP3BMPi(BMP *, int);
extern "C" void AllocStatic__4DMASiP2QW(GIFS *, int, void *);
extern "C" void BuildBmpGifs__FP3BMPiP4GIFS(BMP *, int, GIFS *);
extern "C" void Detach__4DMASPiPP2QW(GIFS *, int *, void **);
extern "C" void BuildClutTex2__FP4CLUTi(CLUT *, int);
extern "C" void BuildClutGifs__FP4CLUTiP4GIFS(CLUT *, int, GIFS *);

#define UPLOAD_PACKET_QUADWORDS 6 // what CFONT::packetBmp and packetClut hold

// Loads a built-in font from its descriptor: the metrics and the glyph table, then the packets that upload its bitmap and
// its palette to the video memory it allocates for them.
extern "C" void func_0015F710(CFONT *font, const FONTD *descriptor, void *videoMemory)
{
    const FONTF *metrics = descriptor->pfontf;
    font->fontk = metrics->fontk;
    CFontBrx_Register(font);
    font->dxChar = metrics->dxChar;
    font->dxSpace = metrics->dxSpace;
    font->lineHeight = metrics->dy;
    font->scaleX = metrics->rScale;
    font->scaleY = metrics->rScale;
    font->cglyff = metrics->cglyff;
    font->aglyff = descriptor->aglyff;
    GIFS gifs;
    BMP *bitmap = descriptor->pbmp;
    CLUT *palette = descriptor->pclut;
    int block = AllocZpr(videoMemory, bitmap->iblock);
    BuildBmpTex0__FP3BMPi(bitmap, block);
    font->tex0 = bitmap->tex0;
    AllocStatic__4DMASiP2QW(&gifs, UPLOAD_PACKET_QUADWORDS, font->packetBmp);
    BuildBmpGifs__FP3BMPiP4GIFS(bitmap, block, &gifs);
    Detach__4DMASPiPP2QW(&gifs, &font->cbBmp, &font->pqwBmp);
    font->cbBmp2 = bitmap->cqw;
    font->pqwBmp2 = bitmap->pvPixels;
    if (palette != 0) {
        block = AllocZpr(videoMemory, palette->iblock);
        BuildClutTex2__FP4CLUTi(palette, block);
        font->tex0 |= palette->tex2;
        AllocStatic__4DMASiP2QW(&gifs, UPLOAD_PACKET_QUADWORDS, font->packetClut);
        BuildClutGifs__FP4CLUTiP4GIFS(palette, block, &gifs);
        Detach__4DMASPiPP2QW(&gifs, &font->cbClut, &font->pqwClut);
        font->cbClut2 = palette->cb2;
        font->pqwClut2 = palette->pqw2;
    }
}
