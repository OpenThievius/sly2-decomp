#include "sly2.h"
#include "cmovietext.h"
#include "fbfont.h"
#include "gmath.h"
extern "C" void RewindMovieText(CMOVIETEXT *text, u8 *newText);
extern "C" unsigned char ReadMovieTextChar(CMOVIETEXT *text);
extern "C" float CMovieText_DxMaxLine(CMOVIETEXT* ptext)
{
    float dxMax = 0.0f;
    float dxLine = 0.0f;
    RewindMovieText(ptext, 0);
    int ch;
    while ((ch = ReadMovieTextChar(ptext)) != 0) {
        if (ch == '\n') {
            dxMax = GMax(dxLine, dxMax);
            dxLine = 0.0f;
        } else {
            dxLine = dxLine + DxFromFontCh(ptext->font, ch) * ptext->glyphScale;
        }
    }
    float r = GMax(dxLine, dxMax);
    dxMax = r;
    return dxMax;
}
