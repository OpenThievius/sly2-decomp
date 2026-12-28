#include "sly2.h"
#include "cref.h"
#include "splicebuiltins.h"
struct CFrame;
extern "C" CRef *RefAddOption__FP5BASICiP4CRef(CRef *prefResult, BASIC *pbasic, s32 optid, CRef *pref);
extern "C" CRef *RefEnsureOption__FP5BASICiP4CRef(CRef *prefResult, BASIC *pbasic, s32 optid, CRef *pref);
extern "C" CRef *RefSetOption__FP5BASICiP4CRef(CRef *prefResult, BASIC *pbasic, s32 optid, CRef *pref);
extern "C" CRef RefGetOption(BASIC *pbasic, int optid);

// Adds, ensures, sets or gets the option arguments[1] of the object arguments[0]; the values to store start at arguments[2].
extern "C" CRef DispatchScriptObjectProperty(int count, CRef *arguments, CFrame *frame, int builtin)
{
    BASIC *object = arguments[0].m_tag.m_pbasic;
    int optionId = arguments[1].m_tag.m_n;
    CRef result;
    result.m_tagk = TAGK_Nil;
    switch (builtin) {
    case BUILTIN_ADD_OBJECT_OPTION: {
        CRef option;
        RefAddOption__FP5BASICiP4CRef(&option, object, optionId, &arguments[2]);
        result = option;
        break;
    }
    case BUILTIN_ENSURE_OBJECT_OPTION: {
        CRef option;
        RefEnsureOption__FP5BASICiP4CRef(&option, object, optionId, &arguments[2]);
        result = option;
        break;
    }
    case BUILTIN_SET_OBJECT_OPTION: {
        CRef option;
        RefSetOption__FP5BASICiP4CRef(&option, object, optionId, &arguments[2]);
        result = option;
        break;
    }
    case BUILTIN_GET_OBJECT_OPTION: {
        CRef option = RefGetOption(object, optionId);
        result = option;
        break;
    }
    }
    return result;
}
