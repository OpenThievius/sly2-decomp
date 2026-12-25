#include "types.h"
// SPDX-License-Identifier: GPL-3.0-or-later
struct CMovieText { int unk0; int unk4; void *pfont; u8 unknown_0xC[0x7C]; float scale; };
extern "C" void RewindMovieText(CMovieText *, int);
extern "C" int ReadMovieTextChar(CMovieText *);
extern "C" float DxFromFontCh(void *, int);
extern "C" float CMovieText_Dx(CMovieText *ptext)
{
    float dx = 0.0f;
    RewindMovieText(ptext, 0);
    int ch;
    while ((ch = ReadMovieTextChar(ptext)) != 0)
        dx += DxFromFontCh(ptext->pfont, ch) * ptext->scale;
    return dx;
}
