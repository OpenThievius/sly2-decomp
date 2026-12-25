#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" void CalculateDmat4(MATRIX4 *, MATRIX4 *, MATRIX4 *);

// Script built-in: the matrix that takes the first matrix to the second.
extern "C" CRef RefOpMatrixCalculateDmat(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.SetTag(TAGK_Matrix);
    CalculateDmat4(arguments[0].m_tag.m_pmatrix, arguments[1].m_tag.m_pmatrix, result.m_tag.m_pmatrix);
    return result;
}
