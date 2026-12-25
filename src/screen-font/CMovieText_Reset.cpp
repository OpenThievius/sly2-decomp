#include "types.h"
#include "rgba.h"
extern "C" {
struct CMOVIETEXT {
    /* 0x00 */ int text;
    /* 0x04 */ int cursor;
    /* 0x08 */ int font;
    /* 0x0C */ int baseFont;
    u8 unknown_0x10[0x4];
    /* 0x14 */ RGBA color;
    /* 0x18 */ RGBA baseColor;
    /* 0x1C */ unsigned int markupColor;
};

#define MARKUP_COLOR 0x80000000 // black, before it takes the text's alpha
#define ALPHA(color) (((char *)&(color))[3])

void CMovieText_UpdateFont(CMOVIETEXT *);

// Goes back to the start of the text, or to a new one, with the base font and color.
void CMovieText_Reset(CMOVIETEXT *text, int newText)
{
    if (newText) text->text = newText;
    text->cursor = text->text;
    text->font = text->baseFont;
    text->color = text->baseColor;
    text->markupColor = MARKUP_COLOR;
    ALPHA(text->markupColor) = ALPHA(text->color);
    CMovieText_UpdateFont(text);
}
}
