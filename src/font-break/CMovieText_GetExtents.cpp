#include "types.h"
#include "cmovietext.h"
extern "C" {
int CMovieText_ClineWrap(void *);
float CMovieText_DxMaxLine(void *);

void CMovieText_GetExtents(CMOVIETEXT *text, float *width, float *height) {
    int lines = CMovieText_ClineWrap(text);
    float maxWidth = CMovieText_DxMaxLine(text);
    float lineHeight = (float)lines * text->lineHeight;
    if (width) *width = maxWidth;
    if (height) *height = lineHeight;
}
}
