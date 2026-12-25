// SPDX-License-Identifier: GPL-3.0-or-later
#include "cfont.h"

extern "C" GLYPH *PglyffFromCh__8CFontBrxc(CFONT *, unsigned char);

// How far a character moves the pen: its glyph's width and a pixel, or a space's width when it has no glyph.
float DxFromCh__8CFontBrxc(CFONT *font, unsigned char character) {
    GLYPH *glyph;

    glyph = PglyffFromCh__8CFontBrxc(font, character);
    if (glyph != 0) {
        return (float)(glyph->width + 1) * font->scaleX;
    }
    return font->scaleX * (float)font->dxSpace;
}
