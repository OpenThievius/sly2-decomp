#include "sly2.h"
#include "sw.h"
#include "rgba.h"
#include "screen.h"
#include "cmovietext.h"
#include "fbsprite.h"
#include "cmovietext_api.h"

#define FONT_GLYPH_UNITS 51.2f // a line's height at a glyph scale of 1

#define FRAME_LEFT 1792.0f // the 512-wide frame, centered in the GS's coordinates
#define DEFAULT_COLOR 0x80808080
#define DEFAULT_ORDER 6

extern SW B_003DD490;
extern "C" QW g_2a2e10; // zeros
extern "C" QW g_2a2e20; // ones

// Constructs a text that stands on its own, at a glyph scale.
extern "C" CMOVIETEXT *InitMovieText(CMOVIETEXT *movieText, int text, float scale)
{
    movieText->text = (u8 *)text;
    movieText->scaleX = 1.0f;
    movieText->glyphScale = scale;
    movieText->scaleY = 1.0f;
    movieText->originX = FRAME_LEFT;
    movieText->originY = GS_FIELD_TOP;
    movieText->x = 0;
    movieText->y = 0;
    movieText->width = 0;
    movieText->height = 0;
    movieText->horizontalJustify = TEXT_JUSTIFY_CENTER;
    movieText->verticalJustify = TEXT_JUSTIFY_CENTER;
    movieText->order = DEFAULT_ORDER;
    movieText->lineHeight = scale * FONT_GLYPH_UNITS;
    u8 *font = ((MOVIEFONTSET *)B_003DD490.pfont)->characters;
    movieText->baseFont = (MOVIEFONT *)font;
    movieText->font = (MOVIEFONT *)font;
    movieText->markupFont = (MOVIEFONT *)(((MOVIEFONTSET *)B_003DD490.pfont)->characters + MOVIE_CHARACTER_BYTES);
    movieText->baseColorWord = DEFAULT_COLOR;
    movieText->baseAddColor.q = g_2a2e10;
    movieText->baseMulColor.q = g_2a2e20;
    RewindMovieText(movieText, 0);
    return movieText;
}
