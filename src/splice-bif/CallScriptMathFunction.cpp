#include "sly2.h"
#include "cref.h"
#include "splicebuiltins.h"
extern "C" CRef *SetF32__4CReff(CRef *, float);
extern float (*g_apfnScriptMath[])(float);

// Calls a one-float math function of the table on an int or a float value and returns its result as a float.
CRef CallScriptMathFunction(CRef *argument, UFOK function)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    float value;
    if (argument->m_tagk == TAGK_F32) {
        value = argument->m_tag.m_g;
    } else {
        value = (float)argument->m_tag.m_n;
    }
    SetF32__4CReff(&result, g_apfnScriptMath[function](value));
    return result;
}
