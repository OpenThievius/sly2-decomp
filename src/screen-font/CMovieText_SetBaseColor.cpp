#include "types.h"
#include "rgba.h"
extern "C" {
struct CMOVIETEXT {
    u8 unknown_0x0[0x14];
    RGBA color;
    RGBA baseColor;
};

void CMovieText_UpdateFont(void *);

void CMovieText_SetBaseColor(CMOVIETEXT *text, const RGBA *color)
{
    text->baseColor = *color;
    text->color = text->baseColor;
    CMovieText_UpdateFont(text);
}
}
