#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" {
QW DecomposeRotateMatrixEuler(MATRIX3 *pmat);
CRef *ConstructScriptValueVectorByValue(CRef *, QW);
}

// Script built-in: the Euler angles of a matrix's rotation, as a vector.
extern "C" CRef GetScriptMatrixEuler(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    ConstructScriptValueVectorByValue(&result, DecomposeRotateMatrixEuler((MATRIX3 *)arguments[0].m_tag.m_pmatrix));
    return result;
}
