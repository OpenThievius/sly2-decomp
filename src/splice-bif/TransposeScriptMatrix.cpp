#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" {
CRef *ConstructScriptValueMatrix(CRef *self, struct MATRIX4 *matrix);
MATRIX4 *TransposeMatrix4(MATRIX4 *transpose, MATRIX4 *source);
}

// Script built-in: the transpose of a matrix.
extern "C" CRef TransposeScriptMatrix(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    MATRIX4 transpose;

    TransposeMatrix4(&transpose, arguments[0].m_tag.m_pmatrix);
    ConstructScriptValueMatrix(&result, &transpose);
    return result;
}
