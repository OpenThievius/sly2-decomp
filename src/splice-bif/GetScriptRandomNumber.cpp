#include "sly2.h"
#include "cref.h"
#include "util_api.h"
struct CFrame;
extern "C" {
extern "C" CRef CRef_RefCoerceF32(CRef *);
float GRandInRange(float, float);
}

// Script built-in: a random number between two others, an int when both are ints and a float otherwise.
extern "C" CRef GetScriptRandomNumber(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.m_tagk = TAGK_Nil;
    if (arguments[0].m_tagk == TAGK_S32 && arguments[1].m_tagk == TAGK_S32) {
        result.SetS32(NRandInRange(arguments[0].m_tag.m_n, arguments[1].m_tag.m_n));
    } else {
        float minimum = CRef_RefCoerceF32(&arguments[0]).m_tag.m_g;
        float maximum = CRef_RefCoerceF32(&arguments[1]).m_tag.m_g;
        result.SetF32(GRandInRange(minimum, maximum));
    }
    return result;
}
