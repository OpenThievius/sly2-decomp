#include "sly2.h"
#include "cfont.h"

#define GIF_REG_AD 0xE // the GIF tag's descriptor of a register write
#define GLYPH_REGISTERS 0x43431 // a glyph's five registers: RGBAQ, then UV and XYZF2 for each of two corners
#define GLYPH_REGISTER_COUNT 5
#define GLYPH_PRIM 0x1D6 // a sprite, textured by UV, blended, antialiased

enum GsRegister {
    GS_PRIM = 0x00,
    GS_TEX0_1 = 0x06,
    GS_TEXFLUSH = 0x3F
};

extern "C" void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
extern "C" void PackAD__4GIFSll(GIFS *, s64, s64);
extern "C" void AddPrimList__4GIFSiUl(GIFS *, int, u64);
extern "C" int FEnsureLoaded__8CFontBrxP4GIFS(CFONT *, GIFS *);

// Goes on drawing with another font: its images, its texture and a new glyph list.
extern "C" void SwitchTex0__8CFontBrxP4GIFS(CFONT *font, GIFS *gifs)
{
    int loaded = FEnsureLoaded__8CFontBrxP4GIFS(font, gifs);
    AddPrimPack__4GIFSiiUl(gifs, 6, 1, GIF_REG_AD);
    if (loaded)
        PackAD__4GIFSll(gifs, GS_TEXFLUSH, 0);
    PackAD__4GIFSll(gifs, GS_TEX0_1, font->tex0);
    PackAD__4GIFSll(gifs, GS_PRIM, GLYPH_PRIM);
    AddPrimList__4GIFSiUl(gifs, GLYPH_REGISTER_COUNT, GLYPH_REGISTERS);
}
