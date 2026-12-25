#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" CRef *CRef_ConstructMatrix(CRef *, MATRIX4 *);

// Script built-in: a copy of a matrix, its translation included.
extern "C" CRef RefOpMatrixDecomposeToRotate(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    CRef_ConstructMatrix(&result, arguments[0].m_tag.m_pmatrix);
    return result;
}
