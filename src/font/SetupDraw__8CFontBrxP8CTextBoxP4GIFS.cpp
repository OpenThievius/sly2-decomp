// SPDX-License-Identifier: GPL-3.0-or-later
#include "cfont.h"

#define GIF_REG_AD 0xE // the GIF tag's descriptor of a register write
#define GLYPH_REGISTERS 0x43431 // a glyph's five registers: RGBAQ, then UV and XYZF2 for each of two corners
#define GLYPH_REGISTER_COUNT 5
#define GLYPH_PRIM 0x1D6 // a sprite, textured by UV, blended, antialiased

enum GsRegister {
    GS_PRIM = 0x00,
    GS_TEX0_1 = 0x06,
    GS_CLAMP_1 = 0x08,
    GS_TEX1_1 = 0x14,
    GS_TEXFLUSH = 0x3F,
    GS_SCISSOR_1 = 0x40,
    GS_ALPHA_1 = 0x42,
    GS_TEST_1 = 0x47
};

#define SCREEN_TO_FRAME_X 0.8f
#define SCREEN_TO_FRAME_Y 0.45454547f
#define FRAME_WIDTH 512.0f
#define ONE_OVER_SCREEN_WIDTH 0.0015625f

#define TEST_COLOR_ONLY 0x31001 // every pixel passes the depth test and leaves the depth as it is
#define ALPHA_NORMAL 0x44       // the source over the destination by the source's alpha
#define TEX1_LINEAR 0x60
#define CLAMP_BOTH 5

extern "C" {
void AddPrimList__4GIFSiUl(GIFS *, int, u64);
void AddPrimPack__4GIFSiiUl(GIFS *, int, int, u64);
int FEnsureLoaded__8CFontBrxP4GIFS(CFONT *, GIFS *);
void PackAD__4GIFSll(GIFS *, int, s64);

// Starts drawing with the font: the scissor of the text box (if any), the font's images, the drawing registers and the
// glyph list DxDrawCh adds to.
void SetupDraw__8CFontBrxP8CTextBoxP4GIFS(CFONT *font, CTextBox *textBox, GIFS *gifs) {
    f32 left;
    f32 top;
    s32 x0;
    s32 x1;
    s32 y0;
    s64 y1;
    s32 loaded;
    s64 test;

    if (textBox != 0) {
        left = textBox->x;
        top = textBox->y;
        x0 = (s32) (left * SCREEN_TO_FRAME_X);
        x1 = (s32) ((left + (textBox->dx * FRAME_WIDTH)) * ONE_OVER_SCREEN_WIDTH) - 1; // retail scales only dx by the frame's width
        y0 = (s32) (top * SCREEN_TO_FRAME_Y);
        y1 = (s32) ((top + textBox->dy) * SCREEN_TO_FRAME_Y) - 1;
        AddPrimPack__4GIFSiiUl(gifs, 0, 1, GIF_REG_AD);
        PackAD__4GIFSll(gifs, GS_SCISSOR_1, x0 | ((s64) x1 << 16) | ((s64) y0 << 32) | (y1 << 48));
    }
    loaded = FEnsureLoaded__8CFontBrxP4GIFS(font, gifs);
    AddPrimPack__4GIFSiiUl(gifs, 6, 1, GIF_REG_AD);
    if (loaded != 0) {
        PackAD__4GIFSll(gifs, GS_TEXFLUSH, 0);
    }
    test = TEST_COLOR_ONLY;
    if (font->fTest != 0) {
        test = font->test;
    }
    PackAD__4GIFSll(gifs, GS_TEST_1, test);
    PackAD__4GIFSll(gifs, GS_ALPHA_1, ALPHA_NORMAL);
    PackAD__4GIFSll(gifs, GS_TEX0_1, font->tex0);
    PackAD__4GIFSll(gifs, GS_TEX1_1, TEX1_LINEAR);
    PackAD__4GIFSll(gifs, GS_CLAMP_1, CLAMP_BOTH);
    PackAD__4GIFSll(gifs, GS_PRIM, GLYPH_PRIM);
    AddPrimList__4GIFSiUl(gifs, GLYPH_REGISTER_COUNT, GLYPH_REGISTERS);
}
}
