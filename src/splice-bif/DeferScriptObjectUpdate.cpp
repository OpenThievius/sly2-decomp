#include "sly2.h"
#include "clock.h"
#include "cref.h"
#include "lo.h"
struct CFrame;
extern "C" CRef CRef_RefCoerceF32(CRef *);

// Script built-in: puts off the next update event of the object arguments[0] until arguments[1] seconds from now.
extern "C" CRef DeferScriptObjectUpdate(int count, CRef *arguments, CFrame *frame)
{
    CRef result;
    result.SetTag(TAGK_Void);
    LO *object = (LO *)arguments[0].m_tag.m_pbasic;
    float delay = CRef_RefCoerceF32(&arguments[1]).m_tag.m_g;
    object->tUpdate = g_2dded0.t + delay;
    return result;
}
