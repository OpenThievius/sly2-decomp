#include "sly2.h"
#include "cref.h"
struct CFrame;
extern "C" CRef *RefAddOption__FP5BASICiP4CRef(CRef *, int, int, CRef *);
extern "C" CRef *RefEnsureOption__FP5BASICiP4CRef(CRef *, int, int, CRef *);
extern "C" CRef *RefSetOption__FP5BASICiP4CRef(CRef *, int, int, CRef *);
extern "C" CRef RefGetOption(int, int);

// The built-ins that share this function, by their index in the table of built-ins.
enum {
    BUILTIN_ADD_OBJECT_OPTION = 0x6C,
    BUILTIN_ENSURE_OBJECT_OPTION = 0x6D,
    BUILTIN_SET_OBJECT_OPTION = 0x6E,
    BUILTIN_GET_OBJECT_OPTION = 0x6F
};

// Adds, ensures, sets or gets the option arguments[1] of the object arguments[0]; the values to store start at arguments[2].
extern "C" CRef RefOpObjectOption__FiP4CRefP6CFrame4BIFK(int count, CRef *arguments, CFrame *frame, int builtin)
{
    int object = arguments[0].m_tag.m_n;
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
