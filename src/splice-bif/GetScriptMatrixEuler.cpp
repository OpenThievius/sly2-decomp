#include "sly2.h"
#include "cref.h"
struct CFrame;
struct Rows3;
extern "C" {
QW DecomposeRotateMatrixEuler(Rows3 *);
CRef *ConstructScriptValueVectorByValue(CRef *, QW);
}

// Script built-in: the Euler angles of a matrix's rotation, as a vector.
extern "C" CRef GetScriptMatrixEuler(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    ConstructScriptValueVectorByValue(&result, DecomposeRotateMatrixEuler((Rows3 *)arguments[0].m_tag.m_pmatrix));
    return result;
}
