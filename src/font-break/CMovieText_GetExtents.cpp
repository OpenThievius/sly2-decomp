#include "types.h"
#include "cmovietext.h"
extern "C" {
int CMovieText_ClineWrap(CMOVIETEXT *);
float CMovieText_DxMaxLine(CMOVIETEXT *);

void CMovieText_GetExtents(CMOVIETEXT *text, float *width, float *height) {
    int cline = CMovieText_ClineWrap(text);
    float dxMax = CMovieText_DxMaxLine(text);
    float dy = (float)cline * text->lineHeight;
    if (width) *width = dxMax;
    if (height) *height = dy;
}
}
