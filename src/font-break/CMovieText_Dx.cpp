#include "types.h"
#include "cmovietext.h"
#include "fbfont.h"
// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" void RewindMovieText(CMOVIETEXT *text, u8 *newText);
extern "C" unsigned char ReadMovieTextChar(CMOVIETEXT *text);
extern "C" float CMovieText_Dx(CMOVIETEXT *ptext)
{
    float dx = 0.0f;
    RewindMovieText(ptext, 0);
    int ch;
    while ((ch = ReadMovieTextChar(ptext)) != 0)
        dx += DxFromFontCh(ptext->font, ch) * ptext->glyphScale;
    return dx;
}
