#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" CRef *ConstructScriptValueMatrix(CRef *self, struct MATRIX4 *matrix);

// Script built-in: a copy of a matrix, its translation included.
extern "C" CRef CopyScriptMatrix(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    ConstructScriptValueMatrix(&result, arguments[0].m_tag.m_pmatrix);
    return result;
}
