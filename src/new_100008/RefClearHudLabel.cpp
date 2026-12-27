#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void ClearHudLabel(BASIC *, int);

extern "C" CRef RefClearHudLabel(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x10};
    int arg;
    RefSetArgsFromSplice(1, args, aotyp, &arg);
    CRef result;
    result.SetTag(TAGK_Void);
    ClearHudLabel(object, arg);
    return result;
}
