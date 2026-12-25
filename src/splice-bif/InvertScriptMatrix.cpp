#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" void FInvertMatrix4__FP7MATRIX4T0(MATRIX4 *, MATRIX4 *);

// Script built-in: the inverse of a matrix.
extern "C" CRef InvertScriptMatrix(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.SetTag(TAGK_Matrix);
    FInvertMatrix4__FP7MATRIX4T0(arguments[0].m_tag.m_pmatrix, result.m_tag.m_pmatrix);
    return result;
}
