#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" {
CRef *SetScriptValueInt(CRef *, int);
CRef *SetF32__4CReff(CRef *, float);
}

// Script built-in: the absolute value of an int or a float, in the same type.
extern "C" CRef GetScriptAbsolute(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    if (arguments[0].m_tagk == TAGK_S32) {
        SetScriptValueInt(&result, arguments[0].m_tag.m_n < 0 ? -arguments[0].m_tag.m_n : arguments[0].m_tag.m_n);
    } else {
        float absolute = arguments[0].m_tag.m_g;
        if (absolute < 0.0f) {
            absolute = -absolute;
        }
        SetF32__4CReff(&result, absolute);
    }
    return result;
}
