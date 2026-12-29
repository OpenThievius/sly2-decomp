#include "cref.h"
float GLimitLm(LM *range, float value);
struct CFrame;
extern "C" {
extern "C" CRef CRef_RefCoerceF32(CRef *);

}

// Script built-in: the number arguments[1] clamped to the range arguments[0].
extern "C" CRef *ClampScriptToRange(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    LM *range = arguments[0].m_tag.m_plm;
    CRef value = CRef_RefCoerceF32(&arguments[1]);
    result->m_tag.m_g = GLimitLm(range, value.m_tag.m_g);
    result->m_tagk = TAGK_F32;
    return result;
}
