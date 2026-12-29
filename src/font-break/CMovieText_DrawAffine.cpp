#include "sly2.h"
#include "cmovietext.h"
#include "fbsprite.h"
#include "shapecharacter.h"
extern "C" void CMovieText_BuildGsMatrix(CMOVIETEXT *text, float *matrix, float *transform);
extern "C" void CMovieText_DrawGlyphs(CMOVIETEXT *, MATRIX4 *, SHAPEPARAM *);
extern "C" void CMovieText_DrawAffine(CMOVIETEXT *ptext, AFFINE2D *pxf, SHAPEPARAM *pparam)
{
    AFFINE2D xf = *pxf;
    float scaleX = xf.a;
    float scaleY = xf.d;
    ptext->scaleY = scaleY;
    xf.d = scaleY * ptext->glyphScale;
    xf.a = scaleX * ptext->glyphScale;
    ptext->scaleX = scaleX;
    xf.f = xf.f + ptext->lineHeight * scaleY;
    MATRIX4 mat;
    CMovieText_BuildGsMatrix(ptext, (float *)&mat, (float *)&xf);
    CMovieText_DrawGlyphs(ptext, &mat, pparam);
}
