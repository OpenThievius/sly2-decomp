#include "cref.h"
extern "C" float atan2f(float, float);

// Script built-in: the angle in radians of the point (arguments[1], arguments[0]), each an int or a float.
extern "C" CRef *GetScriptAtan2(CRef *result, int count, CRef *arguments)
{
    float operands[2] __attribute__((aligned(16)));
    int index;
    for (index = 0; index < 2; index++) {
        if (arguments[index].m_tagk == TAGK_F32)
            operands[index] = arguments[index].m_tag.m_g;
        else
            operands[index] = (float)arguments[index].m_tag.m_n;
    }
    result->m_tag.m_g = atan2f(operands[0], operands[1]);
    result->m_tagk = TAGK_F32;
    return result;
}
