// SPDX-License-Identifier: GPL-3.0-or-later
#include "cfont.h"

// The 640 by 492.8 screen the text is laid out in, and the 512 by 224 frame it is drawn to, centered in the GS's
// coordinates; those and the texel coordinates have four fraction bits.
#define SCREEN_WIDTH 640.0f
#define SCREEN_HEIGHT 492.80002f
#define SCREEN_TO_FRAME_X 0.8f
#define SCREEN_TO_FRAME_Y 0.45454547f
#define FRAME_LEFT 1792.0f
#define FRAME_TOP 1936.0f
#define GS_X(x) ((int)((((x) * SCREEN_TO_FRAME_X) + FRAME_LEFT) * 16.0f))
#define GS_Y(y) ((int)((((y) * SCREEN_TO_FRAME_Y) + FRAME_TOP) * 16.0f))
#define GS_UV(texel) ((texel) * 0x10)
#define TEX0_HEIGHT_SHIFT 30 // TEX0's log2 of the texture height

extern "C" {
void ListRGBAQ__4GIFSUif(GIFS *, unsigned int, float);
void ListUV__4GIFSii(GIFS *, int, int);
void ListXYZF__4GIFSiiii(GIFS *, int, int, int, int);
GLYPH *PglyffFromCh__8CFontBrxc(CFONT *, int);

// Draws a character as a textured sprite when any of it is on the screen, and gives its advance.
float DxDrawCh__8CFontBrxcffUiP4GIFS(CFONT *font, int character, unsigned int color, GIFS *gifs, float x, float y)
{
    GLYPH *glyph = PglyffFromCh__8CFontBrxc(font, character & 0xFF);
    if (glyph != 0) {
        int textureHeight = 1 << (int)(((u64)font->tex0 >> TEX0_HEIGHT_SHIFT) & 0xF);
        float right = x + (float)glyph->width * font->scaleX;
        float bottom = y + (float)font->lineHeight * font->scaleY;
        if ((right >= 0.0f) && (x <= SCREEN_WIDTH) && (bottom >= 0.0f) && (y <= SCREEN_HEIGHT)) {
            // the alpha is halved: the GS's 1.0 is 0x80
            ListRGBAQ__4GIFSUif(gifs, (color & 0xFFFFFF) | ((((color >> 24) + 1) & 0x1FE) << 23), 0.0f);
            ListUV__4GIFSii(gifs, GS_UV(glyph->u), GS_UV(textureHeight - glyph->v));
            ListXYZF__4GIFSiiii(gifs, GS_X(x), GS_Y(y), font->depth, 0);
            ListUV__4GIFSii(gifs, GS_UV(glyph->u + glyph->width), GS_UV(textureHeight - (glyph->v + font->lineHeight)));
            ListXYZF__4GIFSiiii(gifs, GS_X(right), GS_Y(bottom), font->depth, 0);
        }
        return (float)(glyph->width + 1) * font->scaleX;
    }
    return (float)font->dxSpace * font->scaleX;
}
}
