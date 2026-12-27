#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct BASIC;
extern "C" void ClearHandsOff(BASIC *, int);

extern "C" CRef RefClearHandsOff(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x1058};
    int grf;
    RefSetArgsFromSplice(1, args, aotyp, &grf);
    CRef result;
    result.SetTag(TAGK_Void);
    ClearHandsOff(object, grf);
    return result;
}
