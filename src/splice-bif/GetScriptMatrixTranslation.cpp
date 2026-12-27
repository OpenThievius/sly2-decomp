#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" CRef *ConstructScriptValueVector(CRef *self, struct VECTOR *vector);

// Script built-in: a matrix's translation (its fourth row), as a vector.
extern "C" CRef GetScriptMatrixTranslation(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    ConstructScriptValueVector(&result, (VECTOR *)&arguments[0].m_tag.m_pmatrix->row[3]);
    return result;
}
