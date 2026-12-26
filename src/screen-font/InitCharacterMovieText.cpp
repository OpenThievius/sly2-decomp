#include "blot.h"
#include "sw.h"
#include "rgba.h"
#include "cmovietext.h"

#define ONE_OVER_FONT_GLYPH_UNITS 0.01953125f
#define FONT_CHARACTER_BYTES 0x40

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
    movieText->text = (u8 *)text;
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
    u8 *font = ((MOVIEFONT *)B_003DD490.pfont)->characters;
    movieText->baseFont = font;
    movieText->font = font;
    movieText->markupFont = ((MOVIEFONT *)B_003DD490.pfont)->characters + FONT_CHARACTER_BYTES;
    movieText->baseColorWord = character->color;
    movieText->baseAddColor.q = context.addColor;
    movieText->baseMulColor.q = context.mulColor;
    RewindMovieText(movieText, 0);
    return movieText;
}
