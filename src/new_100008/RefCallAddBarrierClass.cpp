#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void AddBarrierClass(BASIC *, int);

extern "C" CRef RefCallAddBarrierClass(BASIC *object, int count, CRef *args)
{
    int aotyp[1] = {7};
    int value;
    RefSetArgsFromSplice(1, args, aotyp, &value);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    AddBarrierClass(object, value);
    return refResult;
}
