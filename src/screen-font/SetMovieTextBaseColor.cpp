#include "types.h"
#include "rgba.h"
#include "cmovietext.h"
extern "C" {

void CMovieText_UpdateFont(CMOVIETEXT *self);

void SetMovieTextBaseColor(CMOVIETEXT *text, const RGBA *color)
{
    text->baseColor = *color;
    text->color = text->baseColor;
    CMovieText_UpdateFont(text);
}
}
