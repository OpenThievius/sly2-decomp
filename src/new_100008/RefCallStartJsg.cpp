#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct BASIC;
extern "C" void StartJsg(BASIC *, int);

extern "C" CRef RefCallStartJsg(BASIC *object, int count, CRef *args)
{
    int aotyp = 8194;
    int value;
    RefSetArgsFromSplice(1, args, &aotyp, &value);
    CRef refResult;
    refResult.SetTag(TAGK_Void);
    StartJsg(object, value);
    return refResult;
}
