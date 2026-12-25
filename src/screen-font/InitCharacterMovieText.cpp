#include "blot.h"
#include "sw.h"
#include "rgba.h"

// A movie's text and the state its codes leave behind as it is read (ReadMovieTextChar).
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

#define ONE_OVER_FONT_GLYPH_UNITS 0.01953125f
#define FONT_CHARACTER_BYTES 0x40

// The movie font: its character dictionary starts with the base font, and the markup font follows it.
struct MOVIEFONT {
    u8 unknown_0x0[0x54];
    s32 characters;
};

// The text character of a movie the text is drawn for.
struct TEXTCHARACTER {
    u8 unknown_0x0[0x8];
    /* 0x08 */ BLOT *blot;
    u8 unknown_0xC[0x10];
    /* 0x1C */ int color;
    /* 0x20 */ float lineHeight;
    /* 0x24 */ float width;
    /* 0x28 */ float height;
    /* 0x2C */ int horizontalJustify;
    /* 0x30 */ int verticalJustify;
};

// What DrawBlotMovie hands to a character's draw function.
struct DRAWCONTEXT {
    QW header;
    QW addColor;
    QW mulColor;
};

extern SW B_003DD490;
extern "C" void RewindMovieText(CMOVIETEXT *, int);

// Constructs the text a movie's text character shows.
CMOVIETEXT *InitCharacterMovieText(CMOVIETEXT *movieText, int text, TEXTCHARACTER *character, char *drawContext)
{
    DRAWCONTEXT context = *(DRAWCONTEXT *)drawContext;
    movieText->text = text;
    movieText->x = 0;
    movieText->y = 0;
    movieText->width = character->width;
    movieText->height = character->height;
    movieText->scaleX = 1.0f;
    movieText->scaleY = 1.0f;
    movieText->horizontalJustify = character->horizontalJustify;
    movieText->verticalJustify = character->verticalJustify;
    movieText->originX = character->blot->pblotSelf->field_0x9C;
    movieText->originY = character->blot->pblotSelf->field_0xA0;
    movieText->order = character->blot->order;
    float lineHeight = character->lineHeight;
    movieText->lineHeight = lineHeight;
    movieText->glyphScale = lineHeight * ONE_OVER_FONT_GLYPH_UNITS;
    int font = ((MOVIEFONT *)B_003DD490.pfont)->characters;
    movieText->baseFont = font;
    movieText->font = font;
    movieText->markupFont = ((MOVIEFONT *)B_003DD490.pfont)->characters + FONT_CHARACTER_BYTES;
    movieText->baseColor = character->color;
    movieText->baseAddColor = context.addColor;
    movieText->baseMulColor = context.mulColor;
    RewindMovieText(movieText, 0);
    return movieText;
}
