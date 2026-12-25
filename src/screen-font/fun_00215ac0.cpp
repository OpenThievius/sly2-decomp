#include "sly2.h"
#include "sw.h"
#include "rgba.h"

// A movie's text and the state its codes leave behind as it is read (CMovieText_ChNext).
struct CMOVIETEXT {
    /* 0x00 */ int text;
    /* 0x04 */ int cursor;
    /* 0x08 */ int font;         // the font in use
    /* 0x0C */ int baseFont;
    /* 0x10 */ int markupFont;   // the one the codes switch to
    /* 0x14 */ RGBA color;
    /* 0x18 */ int baseColor;
    /* 0x1C */ RGBA markupColor;
    /* 0x20 */ QW addColor;
    /* 0x30 */ QW mulColor;
    /* 0x40 */ QW baseAddColor;
    /* 0x50 */ QW baseMulColor;
    /* 0x60 */ int fontChanged;
    /* 0x64 */ float originX;
    /* 0x68 */ float originY;
    /* 0x6C */ int x;
    /* 0x70 */ int y;
    /* 0x74 */ float width;      // to wrap at, 0 for no wrapping
    /* 0x78 */ float height;
    /* 0x7C */ float scaleX;
    /* 0x80 */ float scaleY;
    /* 0x84 */ float lineHeight;
    /* 0x88 */ float glyphScale;
    /* 0x8C */ int verticalJustify;
    /* 0x90 */ int horizontalJustify;
    /* 0x94 */ int order;
};

#define FONT_GLYPH_UNITS 51.2f // a line's height at a glyph scale of 1
#define FONT_CHARACTER_BYTES 0x40

// The movie font: its character dictionary starts with the base font, and the markup font follows it.
struct MOVIEFONT {
    u8 unknown_0x0[0x54];
    s32 characters;
};

#define JUSTIFY_CENTER 1
#define FRAME_LEFT 1792.0f // the 512 by 224 frame, centered in the GS's coordinates
#define FRAME_TOP 1936.0f
#define DEFAULT_COLOR 0x80808080
#define DEFAULT_ORDER 6

extern SW B_003DD490;
extern "C" QW g_2a2e10; // zeros
extern "C" QW g_2a2e20; // ones
extern "C" void CMovieText_Reset(CMOVIETEXT *, int);

// Constructs a text that stands on its own, at a glyph scale.
CMOVIETEXT *func_00215AC0(CMOVIETEXT *movieText, int text, float scale)
{
    movieText->text = text;
    movieText->scaleX = 1.0f;
    movieText->glyphScale = scale;
    movieText->scaleY = 1.0f;
    movieText->originX = FRAME_LEFT;
    movieText->originY = FRAME_TOP;
    movieText->x = 0;
    movieText->y = 0;
    movieText->width = 0;
    movieText->height = 0;
    movieText->horizontalJustify = JUSTIFY_CENTER;
    movieText->verticalJustify = JUSTIFY_CENTER;
    movieText->order = DEFAULT_ORDER;
    movieText->lineHeight = scale * FONT_GLYPH_UNITS;
    int font = ((MOVIEFONT *)B_003DD490.pfont)->characters;
    movieText->baseFont = font;
    movieText->font = font;
    movieText->markupFont = ((MOVIEFONT *)B_003DD490.pfont)->characters + FONT_CHARACTER_BYTES;
    movieText->baseColor = DEFAULT_COLOR;
    movieText->baseAddColor = g_2a2e10;
    movieText->baseMulColor = g_2a2e20;
    CMovieText_Reset(movieText, 0);
    return movieText;
}
