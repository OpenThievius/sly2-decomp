#include "blot.h"
#include "sw.h"
#include "rgba.h"
#include "cmovietext.h"
#include "fbsprite.h"
#include "shapecharacter.h"
#include "cmovietext_api.h"

#define ONE_OVER_FONT_GLYPH_UNITS 0.01953125f

extern SW B_003DD490;

// Constructs the text a movie's text character shows.
extern "C" CMOVIETEXT *InitCharacterMovieText(CMOVIETEXT *movieText, int text, TEXTCHARACTER *character, char *drawContext)
{
    SHAPEPARAM param = *(SHAPEPARAM *)drawContext;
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
    u8 *font = ((MOVIEFONTSET *)B_003DD490.pfont)->characters;
    movieText->baseFont = (MOVIEFONT *)font;
    movieText->font = (MOVIEFONT *)font;
    movieText->markupFont = (MOVIEFONT *)(((MOVIEFONTSET *)B_003DD490.pfont)->characters + MOVIE_CHARACTER_BYTES);
    movieText->baseColorWord = character->color;
    movieText->baseAddColor.q = param.addColor;
    movieText->baseMulColor.q = param.mulColor;
    RewindMovieText(movieText, 0);
    return movieText;
}
