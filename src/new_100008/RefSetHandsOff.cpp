#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void SetHandsOff(BASIC *, int);

extern "C" CRef RefSetHandsOff(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {0x1058};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    SetHandsOff(object, value);
    return refResult;
}
