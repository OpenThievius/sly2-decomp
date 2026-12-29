#include "sly2.h"
#include "screen.h"
#include "cmovietext.h"

extern "C" void CMovieText_BuildGsMatrix(CMOVIETEXT *text, float *matrix, float *transform)
{
    memset(matrix, 0, 0x40);
    matrix[0] = transform[0] * 0.8f;
    matrix[1] = transform[1] * GS_LINES_PER_UNIT;
    matrix[4] = transform[2] * 0.8f;
    matrix[5] = transform[3] * GS_LINES_PER_UNIT;
    matrix[8] = transform[4] * 0.8f + text->originX + 786432.0f;
    matrix[9] = transform[5] * GS_LINES_PER_UNIT + text->originY + 786432.0f;
    matrix[10] = 1.0f;
    matrix[15] = 1.0f;
}
