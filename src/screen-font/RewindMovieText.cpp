#include "types.h"
#include "rgba.h"
#include "cmovietext.h"
extern "C" {

#define MARKUP_COLOR 0x80000000 // black, before it takes the text's alpha

void CMovieText_UpdateFont(CMOVIETEXT *);

// Goes back to the start of the text, or to a new one, with the base font and color.
void RewindMovieText(CMOVIETEXT *text, u8 *newText)
{
    if (newText) text->text = newText;
    text->cursor = text->text;
    text->font = text->baseFont;
    text->color = text->baseColor;
    *(u32 *)&text->markupColor = MARKUP_COLOR;
    text->markupColor.a = text->color.a;
    CMovieText_UpdateFont(text);
}
}
