#include "cref.h"
struct CFrame;
extern "C" {
extern "C" CRef CRef_RefCoerceF32(CRef *);
int FCheckLm__FP2LMf(LM *, float);
}

// Script built-in: whether the number arguments[1] is inside the range arguments[0].
extern "C" CRef *TestScriptInsideRange(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    LM *range = arguments[0].m_tag.m_plm;
    CRef value = CRef_RefCoerceF32(&arguments[1]);
    int isInside = FCheckLm__FP2LMf(range, value.m_tag.m_g) != 0;
    result->m_tagk = TAGK_Bool;
    result->m_tag.m_bool = isInside;
    return result;
}
