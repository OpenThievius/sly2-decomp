/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CRichText (src/font/), which src/mpeg/ draws a subtitle with. C++ only. */
#ifndef SLY2_RICHTEXT_H
#define SLY2_RICHTEXT_H
#include "types.h"
#include "rgba.h"
#include "cfont.h"

union RICHCOLOR {
    u32 word;
    RGBA rgba;
};

// A text and the state its codes leave behind as it is read: ~RRGGBB a color, &c a font, ^nn a scale (units and tenths), each
// ended by the same character and a dot; doubled, the character itself.
struct CRichText {
    /* 0x00 */ unsigned char *text;
    /* 0x04 */ unsigned char *cursor;
    /* 0x08 */ CFONT *font;           // the font in use
    /* 0x0C */ CFONT *baseFont;
    /* 0x10 */ CFONT inlineFont;      // a font code's font, scaled to the base font's line height
    /* 0x150 */ s32 fontChanged;      // the next glyph needs the font's texture set again
    /* 0x154 */ RICHCOLOR color;      // the color in use
    /* 0x158 */ RICHCOLOR markupColor; // the last color code's
    /* 0x15C */ RICHCOLOR baseColor;
    /* 0x160 */ RICHCOLOR inlineFontColor;
    void Reset();
    char ChNext();
    float DxMaxLine();
};

#endif
