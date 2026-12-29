#include "sly2.h"
#include "cref.h"
struct CFrame;
struct CLQ;
extern "C" CRef CRef_RefCoerceF32(CRef *);
extern "C" void FitQuadraticCurve(CLQ *clq, float atZero, float atOne, float end, float atEnd);

// Script built-in: the quadratic fitted through its four numbers (the values at 0 and 1, then a third point's position and value).
extern "C" CRef FitScriptQuadratic(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.SetTag(TAGK_Clq);
    {
        CRef valueAtZero = CRef_RefCoerceF32(&arguments[0]);
        float atZero = valueAtZero.m_tag.m_g;
        CRef valueAtOne = CRef_RefCoerceF32(&arguments[1]);
        float atOne = valueAtOne.m_tag.m_g;
        CRef thirdPosition = CRef_RefCoerceF32(&arguments[2]);
        float position = thirdPosition.m_tag.m_g;
        CRef thirdValue = CRef_RefCoerceF32(&arguments[3]);
        FitQuadraticCurve(result.m_tag.m_pclq, atZero, atOne, position, thirdValue.m_tag.m_g);
    }
    return result;
}
