#include "sly2.h"
#include "screen.h"
struct TEXT { u8 unknown_0x0[0x64]; float xOffset; float yOffset; };

void CMovieText_BuildGsMatrix(TEXT *text, float *out, float *affine)
{
    memset(out, 0, 0x40);
    out[0] = affine[0] * 0.8f;
    out[1] = affine[1] * GS_LINES_PER_UNIT;
    out[4] = affine[2] * 0.8f;
    out[5] = affine[3] * GS_LINES_PER_UNIT;
    out[8] = affine[4] * 0.8f + text->xOffset + 786432.0f;
    out[9] = affine[5] * GS_LINES_PER_UNIT + text->yOffset + 786432.0f;
    out[10] = 1.0f;
    out[15] = 1.0f;
}
