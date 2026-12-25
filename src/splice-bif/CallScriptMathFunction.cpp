#include "sly2.h"
#include "cref.h"
extern "C" CRef *SetF32__4CReff(CRef *, float);
// The index of RefUfo's table of one-float math functions.
enum UFOK {
    SCRIPT_MATH_SQUARE_ROOT,
    SCRIPT_MATH_SINE,
    SCRIPT_MATH_COSINE,
    SCRIPT_MATH_TANGENT,
    SCRIPT_MATH_ARC_SINE,
    SCRIPT_MATH_ARC_COSINE,
    SCRIPT_MATH_ARC_TANGENT,
    SCRIPT_MATH_WRAP_ANGLE
};
extern float (*D_002BBB70[])(float);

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
    SetF32__4CReff(&result, D_002BBB70[function](value));
    return result;
}
