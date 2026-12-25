#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" CRef *CRef_ConstructVector(CRef *, VECTOR *);

// Script built-in: a matrix's translation (its fourth row), as a vector.
extern "C" CRef RefOpMatrixDecomposeToTranslate(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    CRef_ConstructVector(&result, (VECTOR *)&arguments[0].m_tag.m_pmatrix->row[3]);
    return result;
}
